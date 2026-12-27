#ifndef NGUOITHUE_H
#define NGUOITHUE_H

#include <iostream>
#include <string>
#include <sstream>

using namespace std;

class Nguoi {
protected:
    string hoTen;
    string cccd;
    string sdt;
    string ngaySinh;
    string queQuan;

public:
    Nguoi(string ten = "", string id = "", string phone = "", string ns = "", string qq = "")
        : hoTen(ten), cccd(id), sdt(phone), ngaySinh(ns), queQuan(qq) {}

    virtual ~Nguoi() {}

    // Getters
    string getHoTen() const { return hoTen; }
    string getCCCD() const { return cccd; }
    string getSDT() const { return sdt; }
    string getNgaySinh() const { return ngaySinh; }
    string getQueQuan() const { return queQuan; }

    virtual void nhapThongTin() = 0;
    virtual void xuatThongTin() const = 0;
    virtual string toFileString() const = 0;
};

class NguoiThue : public Nguoi {
private:
    string maKhachHang;
    bool isActive;

public:
    NguoiThue(string ten = "", string id = "", string phone = "", string ns = "", string qq = "", string maKH = "", bool active = true)
        : Nguoi(ten, id, phone, ns, qq), maKhachHang(maKH), isActive(active) {}

    string getMaKhachHang() const { return maKhachHang; }
    bool getIsActive() const { return isActive; }
    void setIsActive(bool active) { isActive = active; }

    void nhapThongTin() override {
        cout << "Nhap ma khach hang: "; getline(cin, maKhachHang);
        cout << "Nhap ho ten: "; getline(cin, hoTen);
        cout << "Nhap CCCD: "; getline(cin, cccd);
        cout << "Nhap SDT: "; getline(cin, sdt);
        cout << "Nhap ngay sinh (dd/mm/yyyy): "; getline(cin, ngaySinh);
        cout << "Nhap que quan: "; getline(cin, queQuan);
        isActive = true;
    }

    void xuatThongTin() const override {
        cout << maKhachHang << " | " << hoTen << " | " << cccd << " | " 
             << sdt << " | " << ngaySinh << " | " << queQuan << " | "
             << (isActive ? "Dang thue" : "Da tra phong") << "\n";
    }

    string toFileString() const override {
        stringstream ss;
        ss << maKhachHang << "|" << hoTen << "|" << cccd << "|" 
           << sdt << "|" << ngaySinh << "|" << queQuan << "|" 
           << (isActive ? 1 : 0);
        return ss.str();
    }
};

#endif