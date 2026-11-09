#ifndef PARKING_OOP_FEE_POLICY_H
#define PARKING_OOP_FEE_POLICY_H

#include "Vehicle.h"

#include <memory>
#include <string>

// Giao dien chung cho cac cach thu phi; ParkingManager chi can biet lop nay.
class FeePolicy {
public:
    virtual ~FeePolicy();

    virtual long long TinhPhi(VehicleType loai, int soPhut) const = 0;
    virtual const char* GetTen() const = 0;
    virtual const char* GetMa() const = 0;

    // Phuong thuc tao chinh sach dung chung (Factory Method)
    static std::unique_ptr<FeePolicy> TaoChinhSach(const std::string& ma);
};

class HourlyFeePolicy : public FeePolicy {
public:
    long long TinhPhi(VehicleType loai, int soPhut) const override;
    const char* GetTen() const override;
    const char* GetMa() const override;
};

class FlatFeePolicy : public FeePolicy {
public:
    long long TinhPhi(VehicleType loai, int soPhut) const override;
    const char* GetTen() const override;
    const char* GetMa() const override;
};

#endif
