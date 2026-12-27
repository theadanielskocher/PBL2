#ifndef HOPDONG_H
#define HOPDONG_H

#include <iostream>
#include <string>
#include <sstream>

using namespace std;

class HopDong
{
private:
    string maHopDong;
    string maPhong;
    string maKhachHang;
    string ngayBatDau;
    string ngayHetHan;
    bool isActive; // true (1): Dang hieu luc | false (0): Da thanh ly (Soft Delete)

public:
    HopDong(string maHD = "", string maP = "", string maKH = "", string nBD = "", string nHH = "", bool active = true)
        : maHopDong(maHD), maPhong(maP), maKhachHang(maKH), ngayBatDau(nBD), ngayHetHan(nHH), isActive(active) {}

    string getMaHopDong() const { return maHopDong; }
    string getMaPhong() const { return maPhong; }
    string getMaKhachHang() const { return maKhachHang; }
    string getNgayBatDau() const { return ngayBatDau; }
    string getNgayHetHan() const { return ngayHetHan; }
    bool getIsActive() const { return isActive; }

    void setNgayHetHan(string nHH) { ngayHetHan = nHH; }
    void setIsActive(bool active) { isActive = active; }

    void nhapThongTin()
    {
        cout << "Nhap ma hop dong (VD: HDg01): ";
        getline(cin, maHopDong);
        cout << "Nhap ma phong: ";
        getline(cin, maPhong);
        cout << "Nhap ma khach hang (VD: KH01): ";
        getline(cin, maKhachHang);
        cout << "Nhap ngay bat dau (dd/mm/yyyy): ";
        getline(cin, ngayBatDau);
        cout << "Nhap ngay het han (dd/mm/yyyy): ";
        getline(cin, ngayHetHan);
        isActive = true;
    }

    void xuatThongTin() const
    {
        cout << maHopDong << " | " << maPhong << " | " << maKhachHang << " | "
             << ngayBatDau << " | " << ngayHetHan << " | "
             << (isActive ? "Hieu luc" : "Da thanh ly") << "\n";
    }

    string toFileString() const
    {
        stringstream ss;
        ss << maHopDong << "|" << maPhong << "|" << maKhachHang << "|"
           << ngayBatDau << "|" << ngayHetHan << "|" << (isActive ? "1" : "0");
        return ss.str();
    }
};

#endif