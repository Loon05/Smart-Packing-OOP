#include "ParkingConsoleUI.h"
#include "FeePolicy.h"
#include "ParkingFileStorage.h"

#include <exception>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace {
class KetThucNhap : public std::exception {
public:
    const char* what() const noexcept override {
        return "Da ket thuc luong nhap.";
    }
};
} // namespace

ParkingConsoleUI::ParkingConsoleUI(const std::string& duongDanChinh)
    : quanLy_(new ParkingManager()), duongDanChinh_(duongDanChinh), chuaLuu_(false) {}

int ParkingConsoleUI::Chay() {
    HienThiGioiThieu();
    KhoiTaoDuLieu();

    for (;;) {
        HienThiMenu();
        bool daSuaDoi = false;
        try {
            const int luaChon = NhapSoNguyen("Nhap lua chon: ", 0, 10);
            switch (luaChon) {
            case 0:  return KetThucChuongTrinh(false);
            case 1:  XemDanhSachO(); break;
            case 2:  NhanXe(daSuaDoi); break;
            case 3:  TraXe(daSuaDoi); break;
            case 4:  TraCuu(); break;
            case 5:
                std::cout << "\n--- DANH SACH XE DANG GUI ---\n";
                HienThiDanhSachVe(quanLy_->LayVeDangGui(), false);
                break;
            case 6:  XemThongKe(); break;
            case 7:  DoiChinhSach(daSuaDoi); break;
            case 8:
                std::cout << "\n--- LICH SU VE DA TRA ---\n";
                HienThiDanhSachVe(quanLy_->LayLichSuVe(), true);
                break;
            case 9:  XuatDuLieu(); break;
            case 10: NhapDuLieu(daSuaDoi); break;
            }
        } catch (const KetThucNhap&) {
            return KetThucChuongTrinh(true);
        } catch (const std::exception& loi) {
            std::cout << "Loi: " << loi.what() << '\n';
        }

        if (daSuaDoi) {
            chuaLuu_ = true;
            ThuLuuDuLieu();
        }
    }
}

void ParkingConsoleUI::HienThiGioiThieu() const {
    std::cout << "HE THONG QUAN LY BAI DO XE - OOP C++11\n"
              << "File du lieu chinh: " << duongDanChinh_ << '\n'
              << "Tu dong nap khi mo va luu sau moi lan nhan/tra xe, doi phi, nhap file.\n"
              << "Menu 9/10 xuat/nhap CSV hoac TXT; nhap file se thay the du lieu hien tai.\n"
              << "Bang gia chi de mo phong.\n"
              << "Thoi gian la so phut tu moc chung: 480 = 08:00 ngay 1,\n"
              << "1500 = 01:00 ngay 2. Qua ngay van tiep tuc dem phut.\n"
              << "Mac dinh theo gio: xe may 3000, o to 10000 VND/gio;\n"
              << "lam tron len va thu toi thieu 1 gio.\n";
}

void ParkingConsoleUI::KhoiTaoDuLieu() {
    if (!ParkingFileStorage::FileDaTonTai(duongDanChinh_)) {
        // ParkingManager moi se tao cau hinh mac dinh cua bai xe.
        quanLy_->XuatFile(duongDanChinh_);
        chuaLuu_ = false;
        std::cout << "Chua co file du lieu. Da tao bai xe moi voi 6 o xe may va 4 o o to.\n";
        return;
    }

    std::cout << "\n========== KHOI TAO DU LIEU BAI XE ==========\n"
              << "1. Tiep tuc su dung du lieu cu\n"
              << "2. Tao bai xe moi hoan toan (ghi de du lieu cu)\n";

    const int luaChon = NhapSoNguyen("Lua chon: ", 1, 2);

    if (luaChon == 1) {
        quanLy_->NhapFile(duongDanChinh_);
        chuaLuu_ = false;
        std::cout << "Da nap du lieu tu file chinh.\n";
        return;
    }

    std::cout << "\nCANH BAO: Tao bai xe moi se thay the TOAN BO du lieu cu, "
              << "bao gom ve dang gui va lich su ve.\n";
    const int xacNhan = NhapSoNguyen("Ban chac chan? (1 = Dong y, 0 = Huy): ", 0, 1);

    if (xacNhan == 1) {
        // Thay doi ca doi tuong quan ly trong bo nho, khong chi xoa file.
        quanLy_.reset(new ParkingManager());
        quanLy_->XuatFile(duongDanChinh_);
        chuaLuu_ = false;
        std::cout << "Da tao bai xe moi. Du lieu cu da duoc thay the.\n"
                  << "Cau hinh mac dinh: 6 o xe may, 4 o o to; chua co xe va lich su ve.\n";
    } else {
        quanLy_->NhapFile(duongDanChinh_);
        chuaLuu_ = false;
        std::cout << "Da huy thao tac tao moi. Du lieu cu duoc giu nguyen.\n";
    }
}

// --- Các hàm tiện ích nhập liệu & định dạng ---
std::string ParkingConsoleUI::NhapDong(const std::string& loiNhac) const {
    std::cout << loiNhac;
    std::string dong;
    if (!std::getline(std::cin, dong)) {
        throw KetThucNhap();
    }
    return dong;
}

int ParkingConsoleUI::NhapSoNguyen(const std::string& loiNhac, int nhoNhat, int lonNhat) const {
    for (;;) {
        const std::string dong = NhapDong(loiNhac);
        std::istringstream boDoc(dong);
        int giaTri = 0;
        char kyTuThua = '\0';
        if ((boDoc >> giaTri) && !(boDoc >> kyTuThua)
            && giaTri >= nhoNhat && giaTri <= lonNhat) {
            return giaTri;
        }
        std::cout << "Du lieu khong hop le. Hay nhap so nguyen tu "
                  << nhoNhat << " den " << lonNhat << ".\n";
    }
}

int ParkingConsoleUI::NhapThoiGian(const std::string& loiNhac, int nhoNhat, int lonNhat) const {
    for (;;) {
        const std::string dong = NhapDong(loiNhac);
        const std::string::size_type viTriHaiCham = dong.find(':');
        if (viTriHaiCham != std::string::npos) {
            std::istringstream boDoc(dong);
            int gio = 0, phut = 0;
            char dau = '\0', kyTuThua = '\0';
            if ((boDoc >> gio >> dau >> phut) && dau == ':' && !(boDoc >> kyTuThua)
                && gio >= 0 && phut >= 0 && phut < 60) {
                const long long tongPhut = static_cast<long long>(gio) * 60 + phut;
                if (tongPhut >= nhoNhat && tongPhut <= lonNhat) {
                    return static_cast<int>(tongPhut);
                }
            }
        } else {
            std::istringstream boDoc(dong);
            int giaTri = 0;
            char kyTuThua = '\0';
            if ((boDoc >> giaTri) && !(boDoc >> kyTuThua)
                && giaTri >= nhoNhat && giaTri <= lonNhat) {
                return giaTri;
            }
        }
        std::cout << "Du lieu khong hop le. Hay nhap so phut (vd: 480) hoac gio dang HH:MM (vd: 08:00).\n";
    }
}

std::string ParkingConsoleUI::DinhDangTyLe(double tyLe) const {
    std::ostringstream ketQua;
    ketQua << std::fixed << std::setprecision(1) << tyLe << '%';
    return ketQua.str();
}

std::string ParkingConsoleUI::DinhDangThoiDiem(int soPhut) const {
    std::ostringstream ketQua;
    ketQua << "ngay " << soPhut / 1440 + 1 << ", "
           << std::setfill('0') << std::setw(2) << (soPhut % 1440) / 60
           << ':' << std::setw(2) << soPhut % 60;
    return ketQua.str();
}

// --- Các hàm hiển thị ---
void ParkingConsoleUI::HienThiCanhBao(const ThongKeBaiXe& thongKe) const {
    if (thongKe.CanhBaoGanDay) {
        std::cout << "CANH BAO: Bai do da su dung "
                  << DinhDangTyLe(thongKe.TyLeSuDung)
                  << " (tu 80% tro len). Con " << thongKe.OTrong
                  << " o trong.\n";
    }
}

void ParkingConsoleUI::HienThiChiTietVe(const ParkingTicket& ve) const {
    std::cout << ve << '\n';
    std::cout << "Thoi diem vao: " << DinhDangThoiDiem(ve.GetPhutVao()) << '\n';
    if (ve.DaKetThuc()) {
        std::cout << "Thoi diem ra : " << DinhDangThoiDiem(ve.GetPhutRa()) << '\n';
    }
}

void ParkingConsoleUI::HienThiDanhSachVe(const std::vector<const ParkingTicket*>& danhSach, bool laLichSu) const {
    if (danhSach.empty()) {
        std::cout << (laLichSu ? "Chua co luot gui xe da ket thuc.\n"
                              : "Hien khong co xe dang gui.\n");
        return;
    }
    std::cout << std::left << std::setw(9) << "Ma ve"
              << std::setw(20) << "Bien so" << std::setw(12) << "Loai xe"
              << std::setw(8) << "Ma o" << std::setw(12) << "Phut vao";
    if (laLichSu) {
        std::cout << std::setw(12) << "Phut ra" << "Phi (VND)";
    }
    std::cout << '\n' << std::string(laLichSu ? 82 : 61, '-') << '\n';
    for (std::size_t i = 0; i < danhSach.size(); ++i) {
        const ParkingTicket& ve = *danhSach[i];
        std::cout << std::left << std::setw(9) << ve.GetMaVe()
                  << std::setw(20) << ve.GetXe().GetBienSo()
                  << std::setw(12) << ve.GetXe().GetTenLoai()
                  << std::setw(8) << ve.GetMaO() << std::setw(12) << ve.GetPhutVao();
        if (laLichSu) {
            std::cout << std::setw(12) << ve.GetPhutRa() << ve.GetPhi();
        }
        std::cout << '\n';
    }
}

void ParkingConsoleUI::HienThiThongKeLoai(const char* ten, const ThongKeLoaiXe& thongKe) const {
    std::cout << std::left << std::setw(12) << ten << std::setw(12) << thongKe.TongO
              << std::setw(12) << thongKe.DangGui << std::setw(12) << thongKe.OTrong
              << DinhDangTyLe(thongKe.TyLeSuDung) << '\n';
}

void ParkingConsoleUI::HienThiMenu() const {
    std::cout << "\n=============== QUAN LY BAI DO XE ===============\n"
              << "Chinh sach phi: " << quanLy_->LayChinhSachPhi().GetTen() << '\n'
              << "1. Xem danh sach o do\n"
              << "2. Nhan xe vao bai\n"
              << "3. Tra xe va tinh phi\n"
              << "4. Tra cuu ve / bien so\n"
              << "5. Danh sach xe dang gui\n"
              << "6. Thong ke va doanh thu\n"
              << "7. Thay doi chinh sach tinh phi\n"
              << "8. Lich su ve da tra\n"
              << "9. Xuat file CSV / TXT\n"
              << "10. Nhap file CSV / TXT\n"
              << "0. Thoat\n"
              << "================================================\n";
}

// --- Các hàm xử lý nghiệp vụ menu ---
void ParkingConsoleUI::XemDanhSachO() const {
    const std::vector<ParkingSlot>& danhSach = quanLy_->LayDanhSachO();
    std::cout << "\n--- DANH SACH O DO ---\n"
              << std::left << std::setw(10) << "Ma o"
              << std::setw(14) << "Loai o" << std::setw(20) << "Cach cong (m)"
              << "Trang thai\n" << std::string(60, '-') << '\n';
    for (std::size_t i = 0; i < danhSach.size(); ++i) {
        const ParkingSlot& o = danhSach[i];
        std::cout << std::left << std::setw(10) << o.GetMaO()
                  << std::setw(14) << TenLoaiXe(o.GetLoaiO())
                  << std::setw(20) << o.GetKhoangCach()
                  << (o.CoXe() ? "Da co xe" : "Trong") << '\n';
    }
    std::cout << "Xe duoc tu dong phan vao o trong dung loai, gan cong nhat.\n"
              << "Neu cung khoang cach, uu tien ma o nho hon.\n";
    HienThiCanhBao(quanLy_->ThongKe());
}

void ParkingConsoleUI::NhanXe(bool& daSuaDoi) {
    std::cout << "\n--- NHAN XE VAO BAI ---\n1. Xe may\n2. O to\n";
    const int luaChon = NhapSoNguyen("Loai xe: ", 1, 2);
    const std::string bienSo = NhapDong("Bien so: ");
    const int phutVao = NhapThoiGian("Phut vao (480 = 08:00 ngay 1, hoac nhap HH:MM): ", 0,
                                     std::numeric_limits<int>::max());
    const VehicleType loai = luaChon == 1 ? VehicleType::XeMay : VehicleType::OTo;
    const ParkingTicket& ve = quanLy_->NhanXe(loai, bienSo, phutVao);
    daSuaDoi = true;
    std::cout << "Nhan xe thanh cong. Hay giu ma ve de tra xe.\n";
    HienThiChiTietVe(ve);
    HienThiCanhBao(quanLy_->ThongKe());
}

void ParkingConsoleUI::TraXe(bool& daSuaDoi) {
    std::cout << "\n--- TRA XE VA TINH PHI ---\n"
              << "Ap dung chinh sach hien tai khi tra xe: "
              << quanLy_->LayChinhSachPhi().GetTen() << '\n';
    const int maVe = NhapSoNguyen("Ma ve: ", 1, std::numeric_limits<int>::max());
    const int phutRa = NhapThoiGian("Phut ra (qua ngay thi tiep tuc dem, hoac nhap HH:MM): ", 0,
                                    std::numeric_limits<int>::max());
    const ParkingTicket& ve = quanLy_->TraXe(maVe, phutRa);
    daSuaDoi = true;
    std::cout << "Tra xe thanh cong. O " << ve.GetMaO() << " da duoc giai phong.\n";
    HienThiChiTietVe(ve);
    std::cout << "So tien thanh toan: " << ve.GetPhi() << " VND\n";
}

void ParkingConsoleUI::TraCuu() const {
    std::cout << "\n--- TRA CUU ---\n1. Theo ma ve (gom ca lich su)\n"
              << "2. Theo bien so xe dang gui\n0. Quay lai\n";
    const int luaChon = NhapSoNguyen("Kieu tra cuu: ", 0, 2);
    const ParkingTicket* ve = nullptr;
    if (luaChon == 0) return;

    if (luaChon == 1) {
        const int maVe = NhapSoNguyen("Ma ve: ", 1, std::numeric_limits<int>::max());
        ve = quanLy_->TimVe(maVe);
    } else {
        const std::string bienSo = NhapDong("Bien so: ");
        ve = quanLy_->TimXeDangGui(bienSo);
    }
    if (ve == nullptr) {
        std::cout << "Khong tim thay ve phu hop.\n";
        return;
    }
    HienThiChiTietVe(*ve);
}

void ParkingConsoleUI::XemThongKe() const {
    const ThongKeBaiXe thongKe = quanLy_->ThongKe();
    std::cout << "\n--- THONG KE VA DOANH THU ---\n"
              << "Tong o: " << thongKe.TongO << " | Dang gui: " << thongKe.DangGui
              << " | O trong: " << thongKe.OTrong
              << " | Su dung: " << DinhDangTyLe(thongKe.TyLeSuDung) << '\n'
              << std::left << std::setw(12) << "Loai xe" << std::setw(12) << "Tong o"
              << std::setw(12) << "Dang gui" << std::setw(12) << "O trong"
              << "Su dung\n" << std::string(60, '-') << '\n';
    HienThiThongKeLoai("Xe may", thongKe.XeMay);
    HienThiThongKeLoai("O to", thongKe.OTo);
    std::cout << "So luot da tra: " << thongKe.SoLuotDaTra
              << "\nDoanh thu da thu: " << thongKe.DoanhThu << " VND\n"
              << "Chinh sach hien tai: " << quanLy_->LayChinhSachPhi().GetTen() << '\n';
    HienThiCanhBao(thongKe);
}

void ParkingConsoleUI::DoiChinhSach(bool& daSuaDoi) {
    std::cout << "\n--- THAY DOI CHINH SACH TINH PHI ---\n"
              << "1. Theo gio: xe may 3000 VND/gio, o to 10000 VND/gio\n"
              << "   Lam tron len, toi thieu 1 gio (ke ca gui 0 phut).\n"
              << "2. Theo luot: xe may 8000 VND/luot, o to 25000 VND/luot\n"
              << "0. Giu nguyen\n"
              << "Chinh sach duoc chon tai luc tra xe, ke ca xe da vao truoc do.\n";
    const int luaChon = NhapSoNguyen("Lua chon: ", 0, 2);
    if (luaChon == 0) return;

    quanLy_->DoiChinhSachPhi(FeePolicy::TaoChinhSach(luaChon == 1 ? "HOURLY" : "FLAT"));
    daSuaDoi = true;
    std::cout << "Da doi chinh sach thanh: " << quanLy_->LayChinhSachPhi().GetTen()
              << ". Cac ve tra tiep theo se dung chinh sach nay.\n";
}

void ParkingConsoleUI::XuatDuLieu() const {
    std::cout << "\n--- XUAT FILE CSV / TXT ---\n"
              << "Xuat toan bo o do, ve dang gui, lich su va chinh sach phi.\n"
              << "File .csv va .txt cung dung dinh dang CSV cua chuong trinh.\n";
    const std::string duongDan = NhapDong("Duong dan file xuat (bo trong de huy): ");
    if (duongDan.empty()) return;

    quanLy_->XuatFile(duongDan);
    std::cout << "Da xuat du lieu ra: " << duongDan << '\n';
}

void ParkingConsoleUI::NhapDuLieu(bool& daSuaDoi) {
    std::cout << "\n--- NHAP FILE CSV / TXT ---\n"
              << "File hop le se THAY THE toan bo du lieu bai do hien tai.\n"
              << "File loi se bi tu choi va giu nguyen du lieu hien tai.\n";
    const std::string duongDan = NhapDong("Duong dan file nhap (bo trong de huy): ");
    if (duongDan.empty()) return;

    quanLy_->NhapFile(duongDan);
    daSuaDoi = true;
    std::cout << "Da nhap va thay the du lieu tu: " << duongDan << '\n';
    HienThiCanhBao(quanLy_->ThongKe());
}

bool ParkingConsoleUI::ThuLuuDuLieu() {
    if (!chuaLuu_) return true;

    try {
        quanLy_->XuatFile(duongDanChinh_);
        chuaLuu_ = false;
        std::cout << "Da tu dong luu du lieu vao file chinh.\n";
        return true;
    } catch (const std::exception& loi) {
        std::cout << "CANH BAO: Thao tac da thanh cong trong bo nho, nhung du lieu\n"
                  << "CHUA DUOC LUU vao file chinh: " << duongDanChinh_ << '\n'
                  << "Loi luu file: " << loi.what() << '\n'
                  << "Co the chon muc 9 de xuat ban sao sang duong dan khac.\n"
                  << "Chuong trinh se thu luu lai sau thay doi tiep theo va khi thoat.\n";
        return false;
    }
}

int ParkingConsoleUI::KetThucChuongTrinh(bool doEOF) {
    if (doEOF) {
        std::cout << "\nDa ket thuc luong nhap.\n";
    }
    if (!ThuLuuDuLieu()) {
        std::cerr << "Thoat voi ma loi 1: con du lieu chua luu vao file chinh.\n";
        return 1;
    }
    std::cout << "Du lieu da duoc luu. Da thoat chuong trinh.\n";
    return 0;
}