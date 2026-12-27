#ifndef HOADON_H
#define HOADON_H

#include <iostream>
#include <string>
#include <sstream>

using namespace std;

class HoaDon {
private:
    string maHoaDon;
    string thangNam;
    string maPhong;
    double soDienCu;
    double soDienMoi;
    double soNuocCu;
    double soNuocMoi;
    bool trangThaiThanhToan;

public:
    HoaDon(string maHD = "", string tN = "", string maP = "", double sDC = 0, double sDM = 0, double sNC = 0, double sNM = 0, bool tt = false)
        : maHoaDon(maHD), thangNam(tN), maPhong(maP), soDienCu(sDC), soDienMoi(sDM), soNuocCu(sNC), soNuocMoi(sNM), trangThaiThanhToan(tt) {}

    string getMaHoaDon() const { return maHoaDon; }
    string getMaPhong() const { return maPhong; }
    bool getTrangThaiThanhToan() const { return trangThaiThanhToan; }
    string getThangNam() const { return thangNam; }
    double getSoDienCu() const { return soDienCu; }
    double getSoDienMoi() const { return soDienMoi; }
    double getSoNuocCu() const { return soNuocCu; }
    double getSoNuocMoi() const { return soNuocMoi; }

    void setTrangThaiThanhToan(bool tt) { trangThaiThanhToan = tt; }

    double tinhTienDien(double donGiaDien = 3500) const {
        return (soDienMoi - soDienCu) * donGiaDien;
    }

    double tinhTienNuoc(double donGiaNuoc = 15000) const {
        return (soNuocMoi - soNuocCu) * donGiaNuoc;
    }

    void nhapThongTin() {
        cout << "Nhap ma hoa don: "; 
        getline(cin, maHoaDon);
        
        cout << "Nhap thang/nam (MM/YYYY): "; 
        getline(cin, thangNam);
        
        cout << "Nhap ma phong: "; 
        getline(cin, maPhong);
        
        cout << "Nhap so dien cu: "; 
        cin >> soDienCu;
        
        cout << "Nhap so dien moi: "; 
        cin >> soDienMoi;
        
        cout << "Nhap so nuoc cu: "; 
        cin >> soNuocCu;
        
        cout << "Nhap so nuoc moi: "; 
        cin >> soNuocMoi;
        
        int tt;
        cout << "Trang thai (0 - No, 1 - Da thanh toan): "; 
        cin >> tt;
        trangThaiThanhToan = (tt == 1);
        
        // Xả sạch bộ đệm Enter thừa tránh trôi lệnh cho các lần nhập tiếp theo
        cin.ignore(10000, '\n'); 
    }

    void xuatThongTin() const {
        cout << maHoaDon << " | " << thangNam << " | " << maPhong << " | "
             << (trangThaiThanhToan ? "Da thanh toan" : "No") << "\n";
    }

    string toFileString() const {
        stringstream ss;
        ss << maHoaDon << "|" << thangNam << "|" << maPhong << "|"
           << soDienCu << "|" << soDienMoi << "|"
           << soNuocCu << "|" << soNuocMoi << "|"
           << (trangThaiThanhToan ? 1 : 0);
        return ss.str();
    }
};

#endif