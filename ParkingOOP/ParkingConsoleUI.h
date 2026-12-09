#ifndef PARKING_CONSOLE_UI_H
#define PARKING_CONSOLE_UI_H

#include "ParkingManager.h"
#include <memory>
#include <string>
#include <vector>

class ParkingConsoleUI {
public:
    explicit ParkingConsoleUI(const std::string& duongDanChinh);
    int Chay();

private:
    std::unique_ptr<ParkingManager> quanLy_;
    std::string duongDanChinh_;
    bool chuaLuu_;

    // Nhóm hàm tiện ích nhập liệu & định dạng
    std::string NhapDong(const std::string& loiNhac) const;
    int NhapSoNguyen(const std::string& loiNhac, int nhoNhat, int lonNhat) const;
    int NhapThoiGian(const std::string& loiNhac, int nhoNhat, int lonNhat) const;
    std::string DinhDangTyLe(double tyLe) const;
    std::string DinhDangThoiDiem(int soPhut) const;

    // Nhóm hàm hiển thị
    void HienThiGioiThieu() const;
    void HienThiMenu() const;
    void HienThiCanhBao(const ThongKeBaiXe& thongKe) const;
    void HienThiChiTietVe(const ParkingTicket& ve) const;
    void HienThiDanhSachVe(const std::vector<const ParkingTicket*>& danhSach, bool laLichSu) const;
    void HienThiThongKeLoai(const char* ten, const ThongKeLoaiXe& thongKe) const;

    // Nhóm hàm xử lý từng chức năng menu
    void XemDanhSachO() const;
    void NhanXe(bool& daSuaDoi);
    void TraXe(bool& daSuaDoi);
    void TraCuu() const;
    void XemThongKe() const;
    void DoiChinhSach(bool& daSuaDoi);
    void XuatDuLieu() const;
    void NhapDuLieu(bool& daSuaDoi);

    // Nhóm hàm quản lý lưu trữ & vòng đời
    void KhoiTaoDuLieu();
    bool ThuLuuDuLieu();
    int KetThucChuongTrinh(bool doEOF);
};

#endif // PARKING_CONSOLE_UI_H