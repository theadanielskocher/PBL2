#ifndef QUANLYHOADON_H
#define QUANLYHOADON_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include "Template.h"
#include "HOADON.h"
#include "QUANLYPHONG.h"
#include "UIUtils.h"


class QuanLyHoaDon {
private:
    DoublyLinkedList<HoaDon*> danhSachHoaDon;
    QuanLyPhong& qlp;
    string fileHoaDon = "data/HoaDon.txt";

public:
    QuanLyHoaDon(QuanLyPhong& qlPhong) : qlp(qlPhong) {
        docFileHoaDon();
    }

    ~QuanLyHoaDon() {
        ghiFileHoaDon();
        Node<HoaDon*>* cur = danhSachHoaDon.getHead();
        while (cur != nullptr) {
            delete cur->data;
            cur = cur->next;
        }
    }

	void capNhatThanhToan(string maHoaDon) {
        Node<HoaDon*>* cur = danhSachHoaDon.getHead();
        while (cur != nullptr) {
            if (cur->data->getMaHoaDon() == maHoaDon) {
                if (cur->data->getTrangThaiThanhToan()) {
                    cout << "[THONG BAO] Hoa don nay da duoc thanh toan tu truoc!\n";
                } else {
                    cur->data->setTrangThaiThanhToan(true);
                    ghiFileHoaDon();
                    cout << "[THONG BAO] Cap nhat thanh toan thanh cong!\n";
                }
                return;
            }
            cur = cur->next;
        }
        cout << "[LOI] Khong tim thay ma hoa don!\n";
    }

    void docFileHoaDon() {
        ifstream fin(fileHoaDon);
        if (!fin.is_open()) return;

        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string maHD, tN, maP, sDC, sDM, sNC, sNM, ttStr;

            getline(ss, maHD, '|');
            getline(ss, tN, '|');
            getline(ss, maP, '|');
            getline(ss, sDC, '|');
            getline(ss, sDM, '|');
            getline(ss, sNC, '|');
            getline(ss, sNM, '|');
            getline(ss, ttStr, '|');

            danhSachHoaDon.push_back(new HoaDon(maHD, tN, maP, safeStod(sDC), safeStod(sDM), safeStod(sNC), safeStod(sNM), (ttStr == "1")));
        }
        fin.close();
    }

    void ghiFileHoaDon() {
        if (danhSachHoaDon.getHead() == nullptr) {
            return; 
        }
        ofstream fout(fileHoaDon);
        if (!fout.is_open()) return;

        Node<HoaDon*>* cur = danhSachHoaDon.getHead();
        while (cur != nullptr) {
            fout << cur->data->toFileString() << "\n";
            cur = cur->next;
        }
        fout.close();
    }

        // 1. Kiểm tra trùng mã hóa đơn (Khóa chính)
    bool daTonTaiMaHoaDon(const string& maHD) {
        Node<HoaDon*>* cur = danhSachHoaDon.getHead();
        while (cur != nullptr) {
            if (cur->data->getMaHoaDon() == maHD) {
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    // 2. Kiểm tra trùng kỳ tháng của cùng 1 phòng (Một phòng chỉ có 1 hóa đơn/tháng)
    bool daTonTaiHoaDonTheoThang(const string& maP, const string& thangNam) {
        Node<HoaDon*>* cur = danhSachHoaDon.getHead();
        while (cur != nullptr) {
            if (cur->data->getMaPhong() == maP && cur->data->getThangNam() == thangNam) {
                return true;
            }
            cur = cur->next;
        }
        return false;
    }

    void taoHoaDonMoi()
    {
        cout << "--- TAO HOA DON MOI ---\n";
        string maHD, thangNam, maPhong;

        // 1. Nhap & kiem tra ma hoa don (chong trung)
        cout << "Nhap ma hoa don (VD: HD011): ";
        getline(cin, maHD);
        maHD = trimString(maHD);
        if (daTonTaiMaHoaDon(maHD))
        {
            cout << UI::RED << "[LOI] Ma hoa don " << maHD << " da ton tai trong he thong!\n"
                 << UI::RESET;
            return;
        }

        // 2. Nhap & kiem tra phong ton tai + dang co nguoi thue
        cout << "Nhap ma phong: ";
        getline(cin, maPhong);
        maPhong = trimString(maPhong);
        Phong *phong = qlp.timTheoMa(maPhong);
        if (phong == nullptr)
        {
            cout << UI::RED << "[LOI] Khong tim thay ma phong " << maPhong << " trong he thong!\n"
                 << UI::RESET;
            return;
        }
        if (!phong->getTrangThai())
        {
            cout << UI::RED << "[LOI] Phong [" << maPhong
                 << "] hien dang TRONG (khach da tra phong), khong the lap hoa don!\n"
                 << UI::RESET;
            return;
        }

        // 3. Nhap & kiem tra ky thanh toan (chan lap trung cung thang)
        do
        {
            cout << "Nhap ky thanh toan (mm/yyyy): ";
            getline(cin, thangNam);
            thangNam = trimString(thangNam);
            if (!isValidMonthYearFormat(thangNam))
            {
                cout << UI::RED << "[LOI] Dinh dang sai! Vui long nhap dung mm/yyyy.\n"
                     << UI::RESET;
            }
        } while (!isValidMonthYearFormat(thangNam));

        if (daTonTaiHoaDonTheoThang(maPhong, thangNam))
        {
            cout << UI::RED << "[LOI] Phong " << maPhong
                 << " da co hoa don cho ky " << thangNam
                 << " roi! Khong the tao trung lap.\n"
                 << UI::RESET;
            return;
        }

        // 4. Tu dong lay chi so dien/nuoc cu tu hoa don gan nhat
        double dienCu = 0, nuocCu = 0;
        HoaDon *hdCu = timHoaDonMoiNhatCuaPhong(maPhong);
        if (hdCu != nullptr)
        {
            dienCu = hdCu->getSoDienMoi();
            nuocCu = hdCu->getSoNuocMoi();
            cout << UI::GREEN << "[TU DONG] Ke thua chi so cuoi tu hoa don thang "
                 << hdCu->getThangNam() << ": Dien = " << dienCu
                 << ", Nuoc = " << nuocCu << "\n"
                 << UI::RESET;
        }
        else
        {
            cout << UI::YELLOW << "[THONG BAO] Phong chua co hoa don truoc do. Nhap chi so dau:\n"
                 << UI::RESET;
            cout << "Nhap so dien cu (>= 0): ";
            cin >> dienCu;
            cout << "Nhap so nuoc cu (>= 0): ";
            cin >> nuocCu;
            cin.ignore(10000, '\n');
            if (dienCu < 0 || nuocCu < 0)
            {
                cout << UI::RED << "[LOI] Chi so dien/nuoc cu khong duoc am!\n"
                     << UI::RESET;
                return;
            }
        }

        // 5. Nhap chi so moi & kiem tra moi >= cu
        double dienMoi = 0, nuocMoi = 0;
        cout << "Nhap so dien moi (>= " << dienCu << "): ";
        cin >> dienMoi;
        cout << "Nhap so nuoc moi (>= " << nuocCu << "): ";
        cin >> nuocMoi;
        cin.ignore(10000, '\n');

        if (dienMoi < dienCu || nuocMoi < nuocCu)
        {
            cout << UI::RED << "[LOI] Chi so dien/nuoc moi phai lon hon hoac bang chi so cu!\n"
                 << UI::RESET;
            return;
        }

        // 6. Tao doi tuong, nap vao danh sach va luu file
        HoaDon *hd = new HoaDon(maHD, thangNam, maPhong, dienCu, dienMoi, nuocCu, nuocMoi, false);
        danhSachHoaDon.push_back(hd);
        ghiFileHoaDon();
        cout << UI::GREEN << "[THONG BAO] Tao hoa don " << maHD << " thanh cong!\n"
             << UI::RESET;
    }

    void hienThiDanhSachHDo () {
        cout << string(80,'-') << "\n";
        cout << "| " << std::left
              << std::setw(8)  << "Ma HD"     << " | "
              << std::setw(8)  << "Thang nam"  << " | "
              << std::setw(9)  << "Ma phong"  << " | "
              << std::setw(15) << "Trang thai" << " |\n";
        Node<HoaDon*> *cur = danhSachHoaDon.getHead();
        while (cur != nullptr) {
            cur->data->xuatThongTin();
            cur = cur->next;
        }
        cout << string(80,'-') << "\n";
    }

    void inChiTietHoaDon(string maHoaDon) {
        Node<HoaDon*>* cur = danhSachHoaDon.getHead();
        while (cur != nullptr) {
            if (cur->data->getMaHoaDon() == maHoaDon) {
                Phong* p = qlp.timTheoMa(cur->data->getMaPhong());
                if (p == nullptr) {
                    cout << "[LOI] Phong thuoc hoa don nay khong ton tai!\n";
                    return;
                }
                
                double tienPhong = p->tinhTienPhong();
                double tienDien = cur->data->tinhTienDien();
                double tienNuoc = cur->data->tinhTienNuoc();
                double tongTien = tienPhong + tienDien + tienNuoc;

                cout << "=== CHI TIET HOA DON " << maHoaDon << " ===\n";
                cout << "Thang/Nam: " << cur->data->getThangNam() << "\n";
                cout << "Ma Phong: " << cur->data->getMaPhong() << "\n";
                cout << "Tien Phong: " << fixed << setprecision(0) << tienPhong << "\n";
                cout << "Tien Dien: " << fixed << setprecision(0) << tienDien << "\n";
                cout << "Tien Nuoc: " << fixed << setprecision(0) << tienNuoc << "\n";
                cout << "---------------------------------\n";
                cout << "TONG TIEN: " << fixed << setprecision(0) << tongTien << " VND\n";
                cout << "Trang thai: " << (cur->data->getTrangThaiThanhToan() ? "Da thanh toan" : "Chua thanh toan (No)") << "\n";
                return;
            }
            cur = cur->next;
        }
        cout << "[LOI] Khong tim thay ma hoa don!\n";
    }

    void thongKeDoanhThu(string thangNam) {
        double tongDoanhThu = 0;
        int soHoaDon = 0;
        cout << "=== THONG KE DOANH THU THANG " << thangNam << " ===\n";
        
        Node<HoaDon*>* cur = danhSachHoaDon.getHead();
        while (cur != nullptr) {
            if (cur->data->getThangNam() == thangNam && cur->data->getTrangThaiThanhToan() == true) {
                Phong* p = qlp.timTheoMa(cur->data->getMaPhong());
                if (p != nullptr) {
                    double tongTien = p->tinhTienPhong() + cur->data->tinhTienDien() + cur->data->tinhTienNuoc();
                    tongDoanhThu += tongTien;
                    soHoaDon++;
                }
            }
            cur = cur->next;
        }
        cout << "So hoa don da thu: " << soHoaDon << "\n";
        cout << "Tong doanh thu: " << fixed << setprecision(0) << tongDoanhThu << " VND\n";
    }

    // Trả về tổng tiền còn nợ của một phòng cụ thể
    double tongTienNoPhong(const string& maPhong) {
        double tongNo = 0.0;
        Node<HoaDon*>* cur = danhSachHoaDon.getHead();
        while (cur != nullptr) {
            if (cur->data->getMaPhong() == maPhong && !cur->data->getTrangThaiThanhToan()) {
                Phong* p = qlp.timTheoMa(cur->data->getMaPhong());
                if (p == nullptr) {
                    cout << "[CANH BAO] Phong thuoc hoa don " << cur->data->getMaHoaDon() << " khong ton tai!\n";
                    cur = cur->next;
                    continue; // Chuyển sang xét hóa đơn tiếp theo thay vì return rỗng
                }
                double tienPhong = p->tinhTienPhong();
                double tienDien = cur->data->tinhTienDien();
                double tienNuoc = cur->data->tinhTienNuoc();
                double tongTien = tienPhong + tienDien + tienNuoc;
                tongNo += tongTien;
            }
            cur = cur->next;
        }
        return tongNo;
    }

    // In hóa đơn chưa thanh toán

    void inHoaDonChuaThanhToan(const string& maPhong) {
        bool coNo = false;
        Node<HoaDon*>* cur = danhSachHoaDon.getHead();

        cout << "\n=== CAC HOA DON DANG NO CUA PHONG " << maPhong << " ===\n";

        while (cur != nullptr) {
            if (cur->data->getMaPhong() == maPhong && !cur->data->getTrangThaiThanhToan()) {
                coNo = true;
                inChiTietHoaDon(cur->data->getMaHoaDon()); // Tái sử dụng logic in chuẩn
                cout << "\n";
            }
            cur = cur->next;
        }

        if (!coNo) {
            cout << "[THONG BAO] Phong nay khong con hoa don no nao!\n";
        }
    }

    void layDanhSachPhongCoHoaDon(const string &thangNam, BSTIndex<void *> &daLap, BSTIndex<void *> &chuaThanhToan)
    {
        Node<HoaDon *> *cur = danhSachHoaDon.getHead(); // Đổi tên biến list nếu trong class bạn đặt khác
        while (cur != nullptr)
        {
            if (cur->data->getThangNam() == thangNam)
            {
                daLap.insert(cur->data->getMaPhong(), (void *)1);
                if (!cur->data->getTrangThaiThanhToan())
                {
                    chuaThanhToan.insert(cur->data->getMaPhong(), (void *)1);
                }
            }
            cur = cur->next;
        }
    }

    HoaDon *timHoaDonMoiNhatCuaPhong(const string &maPhong)
    {
        HoaDon *moiNhat = nullptr;
        int kyMax = -1;

        Node<HoaDon *> *cur = danhSachHoaDon.getHead();
        while (cur != nullptr)
        {
            if (cur->data->getMaPhong() == maPhong)
            {
                int ky = UI::parseThangNam(cur->data->getThangNam());
                if (ky > kyMax)
                {
                    kyMax = ky;
                    moiNhat = cur->data;
                }
            }
            cur = cur->next;
        }
        return moiNhat;
    }

    Node<HoaDon*>* getHead() const {
        return danhSachHoaDon.getHead();
    }
};

#endif