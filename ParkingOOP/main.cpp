#include "ParkingConsoleUI.h"
#include "ParkingFileStorage.h"
#include <exception>
#include <iostream>

int main(int argc, char* argv[]) {
    try {
        const std::string duongDanChinh = ParkingFileStorage::LayDuongDanChinh(argc, argv);
        ParkingConsoleUI ungDung(duongDanChinh);
        return ungDung.Chay();
    } catch (const std::exception& loi) {
        std::cerr << "Khong the khoi tao chuong trinh: " << loi.what() << '\n';
        return 1;
    }
}