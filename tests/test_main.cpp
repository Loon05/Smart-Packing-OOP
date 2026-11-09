#include "Vehicle.h"
#include "ParkingSlot.h"
#include "ParkingTicket.h"
#include "FeePolicy.h"
#include "ParkingManager.h"
#include "ParkingFileStorage.h"

#include <cassert>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace {

void InTieuDe(const char* ma, const char* ten) {
    std::cout << "[TEST " << ma << "] " << ten << "... ";
}

void InThanhCong() {
    std::cout << "DAT (PASSED)\n";
}

// Xoa file tam neu ton tai
void XoaFileTam(const std::string& duongDan) {
    std::remove(duongDan.c_str());
}

// T01: Tao Car, Motorbike -> Dung loai xe qua Vehicle
void TestT01_TaoPhuongTien() {
    InTieuDe("T01", "Tao Car, Motorbike, kiem tra da hinh qua Vehicle");

    Motorbike mb(" 29a-12345 ");
    Car c("30b-67890");

    const Vehicle& v1 = mb;
    const Vehicle& v2 = c;

    assert(v1.GetBienSo() == "29A-12345");
    assert(v1.GetLoai() == VehicleType::XeMay);
    assert(std::string(v1.GetTenLoai()) == "Xe may");

    assert(v2.GetBienSo() == "30B-67890");
    assert(v2.GetLoai() == VehicleType::OTo);
    assert(std::string(v2.GetTenLoai()) == "O to");

    InThanhCong();
}

// T02 & T03: Xe vao khi con cho -> Dung loai o, gan cong nhat; hoa khoang cach uu tien ma o nho hon
void TestT02_T03_ChonODungVaUuTien() {
    InTieuDe("T02-T03", "Xe vao chon o dung loai, gan cong nhat, hoa thi chon ma nho");

    ParkingManager ql;
    // O xe may: 101(20m), 102(5m), 103(12m), 104(5m), 105(30m), 106(18m)
    // O o to: 201(25m), 202(8m), 203(8m), 204(16m)

    // Xe may 1: phai vao o 102 (5m, ma nho hon 104)
    const ParkingTicket& ve1 = ql.NhanXe(VehicleType::XeMay, "29M1-001", 480);
    assert(ve1.GetMaO() == 102);

    // Xe may 2: phai vao o 104 (5m)
    const ParkingTicket& ve2 = ql.NhanXe(VehicleType::XeMay, "29M1-002", 485);
    assert(ve2.GetMaO() == 104);

    // Xe may 3: phai vao o 103 (12m)
    const ParkingTicket& ve3 = ql.NhanXe(VehicleType::XeMay, "29M1-003", 490);
    assert(ve3.GetMaO() == 103);

    // O to 1: phai vao o 202 (8m, ma nho hon 203)
    const ParkingTicket& ve4 = ql.NhanXe(VehicleType::OTo, "30A-001", 495);
    assert(ve4.GetMaO() == 202);

    // O to 2: phai vao o 203 (8m)
    const ParkingTicket& ve5 = ql.NhanXe(VehicleType::OTo, "30A-002", 500);
    assert(ve5.GetMaO() == 203);

    InThanhCong();
}

// T04: Bien so dang gui -> Tu choi, khong tao ve
void TestT04_TuChoiBienSoTrung() {
    InTieuDe("T04", "Tu choi bien so dang gui bi trung");

    ParkingManager ql;
    ql.NhanXe(VehicleType::XeMay, "29A-99999", 480);

    bool daBatLoi = false;
    try {
        // Thu nhan lai cung bien so (chu thuong va co khoang trang)
        ql.NhanXe(VehicleType::XeMay, "  29a-99999  ", 500);
    } catch (const std::invalid_argument&) {
        daBatLoi = true;
    }
    assert(daBatLoi);
    assert(ql.LayVeDangGui().size() == 1);

    InThanhCong();
}

// T05: Het o xe may, con o o to -> Khong lay o o to
void TestT05_HetOXeMayKhongLayOOTo() {
    InTieuDe("T05", "Het o xe may, khong duoc lay o o to");

    ParkingManager ql;
    // Nhan du 6 xe may vao cac o 101-106
    for (int i = 1; i <= 6; ++i) {
        std::string bs = "29M-" + std::to_string(i);
        ql.NhanXe(VehicleType::XeMay, bs, 480);
    }
    assert(ql.ThongKe().XeMay.OTrong == 0);
    assert(ql.ThongKe().OTo.OTrong == 4);

    bool daBatLoi = false;
    try {
        ql.NhanXe(VehicleType::XeMay, "29M-7", 490);
    } catch (const std::runtime_error&) {
        daBatLoi = true;
    }
    assert(daBatLoi);
    assert(ql.ThongKe().OTo.OTrong == 4);

    InThanhCong();
}

// T06: Gui 75 phut (theo gio) -> Tinh 2 gio = 6.000 d cho xe may, 20.000 d cho o to
void TestT06_TinhPhiTheoGio() {
    InTieuDe("T06", "Tinh phi theo gio (75 phut = 2 gio)");

    HourlyFeePolicy policy;
    assert(policy.TinhPhi(VehicleType::XeMay, 0) == 3000LL);     // Toi thieu 1 gio
    assert(policy.TinhPhi(VehicleType::XeMay, 60) == 3000LL);    // Dung 1 gio
    assert(policy.TinhPhi(VehicleType::XeMay, 61) == 6000LL);    // Lam tron 2 gio
    assert(policy.TinhPhi(VehicleType::XeMay, 75) == 6000LL);    // 75 phut = 2 gio: 6.000 VND
    assert(policy.TinhPhi(VehicleType::OTo, 75) == 20000LL);     // 75 phut = 2 gio: 20.000 VND

    InThanhCong();
}

// T07: Phut ra nho hon phut vao -> Bao loi, o van co xe
void TestT07_PhutRaNhoHonPhutVao() {
    InTieuDe("T07", "Phut ra nho hon phut vao bi bao loi va giu nguyen trang thai");

    ParkingManager ql;
    const ParkingTicket& ve = ql.NhanXe(VehicleType::XeMay, "29A-12345", 480);
    const int maVe = ve.GetMaVe();
    const int maO = ve.GetMaO();

    bool daBatLoi = false;
    try {
        ql.TraXe(maVe, 479);
    } catch (const std::invalid_argument&) {
        daBatLoi = true;
    }
    assert(daBatLoi);

    // Kiem tra xe van dang gui, o van co xe, doanh thu = 0
    const ParkingTicket* veTim = ql.TimVe(maVe);
    assert(veTim != NULL && !veTim->DaKetThuc());
    assert(ql.TimXeDangGui("29A-12345") != NULL);
    assert(ql.ThongKe().DoanhThu == 0);

    const std::vector<ParkingSlot>& danhSachO = ql.LayDanhSachO();
    for (std::size_t i = 0; i < danhSachO.size(); ++i) {
        if (danhSachO[i].GetMaO() == maO) {
            assert(danhSachO[i].CoXe());
        }
    }

    InThanhCong();
}

// T08: Ma ve khong ton tai -> Bao loi, khong doi du lieu
void TestT08_MaVeKhongTonTai() {
    InTieuDe("T08", "Ma ve khong ton tai bi tu choi");

    ParkingManager ql;
    bool daBatLoi = false;
    try {
        ql.TraXe(999999, 500);
    } catch (const std::invalid_argument&) {
        daBatLoi = true;
    }
    assert(daBatLoi);
    assert(ql.ThongKe().DoanhThu == 0);

    InThanhCong();
}

// T09: Tra lai ve da dong -> Tu choi, doanh thu khong tang
void TestT09_TraLaiVeDaDong() {
    InTieuDe("T09", "Tra lai ve da dong bi tu choi, doanh thu khong tang");

    ParkingManager ql;
    const ParkingTicket& ve = ql.NhanXe(VehicleType::XeMay, "29A-12345", 480);
    const int maVe = ve.GetMaVe();
    ql.TraXe(maVe, 555); // 75 phut -> 6000 VND
    assert(ql.ThongKe().DoanhThu == 6000LL);

    bool daBatLoi = false;
    try {
        ql.TraXe(maVe, 600);
    } catch (const std::invalid_argument&) {
        daBatLoi = true;
    }
    assert(daBatLoi);
    assert(ql.ThongKe().DoanhThu == 6000LL);

    InThanhCong();
}

// T10: Doi chinh sach -> Dung cong thuc moi khi tra xe
void TestT10_DoiChinhSach() {
    InTieuDe("T10", "Doi chinh sach phi dung cong thuc moi (FLAT: 25.000 d cho o to)");

    ParkingManager ql;
    const ParkingTicket& ve = ql.NhanXe(VehicleType::OTo, "30A-88888", 480);
    const int maVe = ve.GetMaVe();

    // Doi sang chinh sach theo luot
    ql.DoiChinhSachPhi(FeePolicy::TaoChinhSach("FLAT"));
    assert(std::string(ql.LayChinhSachPhi().GetMa()) == "FLAT");

    const ParkingTicket& veTra = ql.TraXe(maVe, 490);
    assert(veTra.GetPhi() == 25000LL);
    assert(ql.ThongKe().DoanhThu == 25000LL);

    InThanhCong();
}

// T11: Ty le su dung tu 80% -> Hien canh bao
void TestT11_CanhBaoTyLe80PhanTram() {
    InTieuDe("T11", "Canh bao khi ty le su dung dat tu 80%");

    ParkingManager ql;
    // 7 xe = 70% -> chua canh bao
    for (int i = 1; i <= 6; ++i) {
        ql.NhanXe(VehicleType::XeMay, "29M-" + std::to_string(i), 480);
    }
    ql.NhanXe(VehicleType::OTo, "30A-1", 480);
    assert(!ql.ThongKe().CanhBaoGanDay);

    // Xe thu 8 (8/10 = 80%) -> phai canh bao
    ql.NhanXe(VehicleType::OTo, "30A-2", 480);
    assert(ql.ThongKe().CanhBaoGanDay);

    InThanhCong();
}

// T12: Tao nhieu ve -> Ma ve khac nhau va tang dan
void TestT12_MaVeDuyNhatTangDan() {
    InTieuDe("T12", "Tao nhieu ve co ma duy nhat va tang dan");

    ParkingManager ql;
    const ParkingTicket& v1 = ql.NhanXe(VehicleType::XeMay, "29B-1", 480);
    const ParkingTicket& v2 = ql.NhanXe(VehicleType::XeMay, "29B-2", 480);
    const ParkingTicket& v3 = ql.NhanXe(VehicleType::XeMay, "29B-3", 480);

    assert(v1.GetMaVe() < v2.GetMaVe());
    assert(v2.GetMaVe() < v3.GetMaVe());

    InThanhCong();
}

// T13: Xu ly nhap lieu va chuoi an toan
void TestT13_NhapLieuAnToan() {
    InTieuDe("T13", "Chuan hoa bien so va kiem tra hop le");

    assert(Vehicle::ChuanHoaBienSo("  29a-123.45  ") == "29A-123.45");
    assert(Vehicle::ChuanHoaBienSo("30f - 99999") == "30F-99999");

    bool loiRong = false;
    try {
        Vehicle::ChuanHoaBienSo("   \t   ");
    } catch (const std::invalid_argument&) {
        loiRong = true;
    }
    assert(loiRong);

    InThanhCong();
}

// T14: Tra het xe -> Ty le ve 0%, doanh thu giu nguyen
void TestT14_TraHetXe() {
    InTieuDe("T14", "Tra het xe: ty le ve 0%, doanh thu giu nguyen");

    ParkingManager ql;
    const ParkingTicket& v1 = ql.NhanXe(VehicleType::XeMay, "29C-1", 480);
    const int m1 = v1.GetMaVe();
    const ParkingTicket& v2 = ql.NhanXe(VehicleType::OTo, "30C-2", 480);
    const int m2 = v2.GetMaVe();

    ql.TraXe(m1, 540); // 60 phut = 1 gio xe may = 3000
    ql.TraXe(m2, 540); // 60 phut = 1 gio o to = 10000

    ThongKeBaiXe tk = ql.ThongKe();
    assert(tk.DangGui == 0);
    assert(tk.OTrong == 10);
    assert(tk.TyLeSuDung == 0.0);
    assert(tk.DoanhThu == 13000LL);
    assert(tk.SoLuotDaTra == 2);

    InThanhCong();
}

// T15: Bien so rong, so phut am -> Tu choi
void TestT15_DuLieuRongHoacAm() {
    InTieuDe("T15", "Tu choi bien so rong hoac so phut vao am");

    ParkingManager ql;
    bool loiBs = false;
    try {
        ql.NhanXe(VehicleType::XeMay, "", 480);
    } catch (const std::invalid_argument&) {
        loiBs = true;
    }
    assert(loiBs);

    bool loiPhut = false;
    try {
        ql.NhanXe(VehicleType::XeMay, "29A-12345", -10);
    } catch (const std::invalid_argument&) {
        loiPhut = true;
    }
    assert(loiPhut);

    InThanhCong();
}

// T16: Xuat roi nhap -> Giu ma ve, o co xe, lich su, doanh thu, chinh sach
void TestT16_XuatRoiNhap() {
    InTieuDe("T16", "Xuat du lieu ra file roi nhap lai toan ven");

    const std::string fileTam = "test_t16_tmp.csv";
    XoaFileTam(fileTam);

    ParkingManager ql1;
    ql1.DoiChinhSachPhi(FeePolicy::TaoChinhSach("FLAT"));
    const ParkingTicket& v1 = ql1.NhanXe(VehicleType::XeMay, "29A-11111", 480);
    const int m1 = v1.GetMaVe();
    const ParkingTicket& v2 = ql1.NhanXe(VehicleType::OTo, "30A-22222", 500);
    const int m2 = v2.GetMaVe();

    // Tra xe 1
    ql1.TraXe(m1, 560);
    ql1.XuatFile(fileTam);

    // Nap vao manager moi
    ParkingManager ql2;
    ql2.NhapFile(fileTam);

    assert(std::string(ql2.LayChinhSachPhi().GetMa()) == "FLAT");
    assert(ql2.ThongKe().DoanhThu == ql1.ThongKe().DoanhThu);
    assert(ql2.LayVeDangGui().size() == 1);
    assert(ql2.LayLichSuVe().size() == 1);

    const ParkingTicket* veTimDangGui = ql2.TimVe(m2);
    assert(veTimDangGui != NULL && !veTimDangGui->DaKetThuc());
    assert(veTimDangGui->GetXe().GetBienSo() == "30A-22222");

    const ParkingTicket* veTimLichSu = ql2.TimVe(m1);
    assert(veTimLichSu != NULL && veTimLichSu->DaKetThuc());
    assert(veTimLichSu->GetXe().GetBienSo() == "29A-11111");

    XoaFileTam(fileTam);
    InThanhCong();
}

// T17: Dong roi mo lai -> Khoi phuc du lieu; ma ve tiep tuc tang
void TestT17_DongMoLaiMaVeTang() {
    InTieuDe("T17", "Dong va mo lai: ma ve moi tiep tuc tang");

    const std::string fileTam = "test_t17_tmp.csv";
    XoaFileTam(fileTam);

    ParkingManager ql1;
    const ParkingTicket& v1 = ql1.NhanXe(VehicleType::XeMay, "29A-12345", 480);
    const int maCu = v1.GetMaVe();
    ql1.XuatFile(fileTam);

    ParkingManager ql2;
    ql2.NhapFile(fileTam);
    const ParkingTicket& v2 = ql2.NhanXe(VehicleType::OTo, "30A-67890", 500);
    assert(v2.GetMaVe() > maCu);

    XoaFileTam(fileTam);
    InThanhCong();
}

// T18: Nhap file loi -> Tu choi, khong doi du lieu va bo dem
void TestT18_TuChoiFileLoi() {
    InTieuDe("T18", "Tu choi file loi khong hop le ma khong lam mat du lieu");

    const std::string fileLoi = "test_t18_loi.csv";

    // 1. File thieu END
    {
        std::ofstream out(fileLoi.c_str());
        out << "PARKING_OOP,1\nPOLICY,HOURLY\nCOUNTER,1\n";
    }
    ParkingManager ql;
    ql.NhanXe(VehicleType::XeMay, "29A-11111", 480);
    const int soVeBanDau = ParkingTicket::GetSoVeDaTao();

    bool daBatLoi = false;
    try {
        ql.NhapFile(fileLoi);
    } catch (const std::runtime_error&) {
        daBatLoi = true;
    }
    assert(daBatLoi);
    assert(ql.LayVeDangGui().size() == 1);
    assert(ql.LayVeDangGui()[0]->GetXe().GetBienSo() == "29A-11111");
    assert(ParkingTicket::GetSoVeDaTao() == soVeBanDau);

    // 2. File sai sai tong doanh thu trong END
    {
        std::ofstream out(fileLoi.c_str());
        out << "PARKING_OOP,1\nPOLICY,HOURLY\nCOUNTER,1\n"
            << "SLOT,101,MOTORBIKE,20\nSLOT,102,MOTORBIKE,5\nSLOT,103,MOTORBIKE,12\n"
            << "SLOT,104,MOTORBIKE,5\nSLOT,105,MOTORBIKE,30\nSLOT,106,MOTORBIKE,18\n"
            << "SLOT,201,CAR,25\nSLOT,202,CAR,8\nSLOT,203,CAR,8\nSLOT,204,CAR,16\n"
            << "TICKET,1,MOTORBIKE,29A-1,102,480,540,3000,CLOSED\n"
            << "END,10,1,99999\n"; // 99999 khong khop 3000
    }
    daBatLoi = false;
    try {
        ql.NhapFile(fileLoi);
    } catch (const std::runtime_error&) {
        daBatLoi = true;
    }
    assert(daBatLoi);
    assert(ql.LayVeDangGui().size() == 1);

    XoaFileTam(fileLoi);
    InThanhCong();
}

// T19: Ghi file that bai -> Giu ban cu, bao chua luu
void TestT19_GhiFileThatBai() {
    InTieuDe("T19", "Ghi file vao duong dan khong hop le bi nem ngoai le");

    ParkingManager ql;
    ql.NhanXe(VehicleType::XeMay, "29A-12345", 480);

    bool daBatLoi = false;
    try {
        // Thu muc khong ton tai
        ql.XuatFile("thu_muc_khong_ton_tai_xyz/data.csv");
    } catch (const std::exception&) {
        daBatLoi = true;
    }
    assert(daBatLoi);

    InThanhCong();
}

// T20: CSV co dau phay/nhay kep, BOM, CRLF
void TestT20_CSVCoBOMVaDauDacBiet() {
    InTieuDe("T20", "Doc/ghi CSV chua dau phay, nhay kep, UTF-8 BOM, CRLF");

    const std::string fileTam = "test_t20_tmp.csv";
    XoaFileTam(fileTam);

    // Ghi file co BOM UTF-8 va CRLF \r\n
    {
        std::ofstream out(fileTam.c_str(), std::ios::binary);
        // UTF-8 BOM: EF BB BF
        const unsigned char bom[] = {0xEF, 0xBB, 0xBF};
        out.write(reinterpret_cast<const char*>(bom), sizeof(bom));
        out << "PARKING_OOP,1\r\n"
            << "POLICY,HOURLY\r\n"
            << "COUNTER,5\r\n"
            << "SLOT,101,MOTORBIKE,20\r\nSLOT,102,MOTORBIKE,5\r\nSLOT,103,MOTORBIKE,12\r\n"
            << "SLOT,104,MOTORBIKE,5\r\nSLOT,105,MOTORBIKE,30\r\nSLOT,106,MOTORBIKE,18\r\n"
            << "SLOT,201,CAR,25\r\nSLOT,202,CAR,8\r\nSLOT,203,CAR,8\r\nSLOT,204,CAR,16\r\n"
            << "TICKET,5,MOTORBIKE,\"29-A,1234\",102,480,-1,0,ACTIVE\r\n"
            << "END,10,1,0\r\n";
    }

    ParkingManager ql;
    ql.NhapFile(fileTam);

    assert(ql.LayVeDangGui().size() == 1);
    assert(ql.LayVeDangGui()[0]->GetXe().GetBienSo() == "29-A,1234");

    // Xuat lai va kiem tra
    ql.XuatFile(fileTam);
    ParkingManager ql2;
    ql2.NhapFile(fileTam);
    assert(ql2.LayVeDangGui().size() == 1);
    assert(ql2.LayVeDangGui()[0]->GetXe().GetBienSo() == "29-A,1234");

    XoaFileTam(fileTam);
    InThanhCong();
}

// T21: Nhap ban sao cu -> Du lieu thay the, bo dem khong giam
void TestT21_NhapBanSaoCuBoDemKhongGiam() {
    InTieuDe("T21", "Nhap ban sao cu thay the du lieu nhung bo dem khong giam");

    const std::string fileTam = "test_t21_tmp.csv";
    XoaFileTam(fileTam);

    ParkingManager ql;
    // Tao nhieu ve de tang bo dem
    for (int i = 0; i < 3; ++i) {
        ql.NhanXe(VehicleType::XeMay, "29A-" + std::to_string(i), 480);
    }
    const int boDemHienTai = ParkingTicket::GetSoVeDaTao();

    // Tao file cu co COUNTER = 1
    {
        std::ofstream out(fileTam.c_str(), std::ios::binary);
        out << "PARKING_OOP,1\nPOLICY,HOURLY\nCOUNTER,1\n"
            << "SLOT,101,MOTORBIKE,20\nSLOT,102,MOTORBIKE,5\nSLOT,103,MOTORBIKE,12\n"
            << "SLOT,104,MOTORBIKE,5\nSLOT,105,MOTORBIKE,30\nSLOT,106,MOTORBIKE,18\n"
            << "SLOT,201,CAR,25\nSLOT,202,CAR,8\nSLOT,203,CAR,8\nSLOT,204,CAR,16\n"
            << "END,10,0,0\n";
    }

    ql.NhapFile(fileTam);
    // Bo dem khong bao gio giam
    assert(ParkingTicket::GetSoVeDaTao() >= boDemHienTai);

    XoaFileTam(fileTam);
    InThanhCong();
}

} // namespace

int main() {
    std::cout << "====================================================\n";
    std::cout << "  HE THONG KIEM THU TU DONG - QUAN LY BAI DO XE OOP\n";
    std::cout << "====================================================\n";

    TestT01_TaoPhuongTien();
    TestT02_T03_ChonODungVaUuTien();
    TestT04_TuChoiBienSoTrung();
    TestT05_HetOXeMayKhongLayOOTo();
    TestT06_TinhPhiTheoGio();
    TestT07_PhutRaNhoHonPhutVao();
    TestT08_MaVeKhongTonTai();
    TestT09_TraLaiVeDaDong();
    TestT10_DoiChinhSach();
    TestT11_CanhBaoTyLe80PhanTram();
    TestT12_MaVeDuyNhatTangDan();
    TestT13_NhapLieuAnToan();
    TestT14_TraHetXe();
    TestT15_DuLieuRongHoacAm();
    TestT16_XuatRoiNhap();
    TestT17_DongMoLaiMaVeTang();
    TestT18_TuChoiFileLoi();
    TestT19_GhiFileThatBai();
    TestT20_CSVCoBOMVaDauDacBiet();
    TestT21_NhapBanSaoCuBoDemKhongGiam();

    std::cout << "====================================================\n";
    std::cout << "  TAT CA CAC CA KIEM THU (T01 - T21) DA DAT 100%!\n";
    std::cout << "====================================================\n";
    return 0;
}
