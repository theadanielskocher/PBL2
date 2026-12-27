#ifndef QUANLYPHONG_H
#define QUANLYPHONG_H

#include <iostream>
#include <fstream>
#include <string>
#include "PHONG.h"
#include "Template.h"
#include "Utils.h"
#include "BSTIndex.h"

class QuanLyPhong {
    private:
        DoublyLinkedList<Phong*> danhSachPhong;
        BSTIndex<Phong*> chiMucMaPhong;
        string fileName;
        string fileCauHinh;
    
    public:
        QuanLyPhong (string file = "Phong.txt") : fileName (file) {
            docFile();
        }

        ~QuanLyPhong () {
            ghiFile();
            Node<Phong*>* cur = danhSachPhong.getHead();
            while (cur != nullptr) {
                delete cur->data;
                cur = cur->next;
            }
        }

        static void docCauHinhGia(const string& fileConfig = "data/CauHinh.txt") {
            ifstream fin(fileConfig);
            if (fin.is_open()) {
                double giaCB, phiVIP;
                if (fin >> giaCB >> phiVIP) {
                    Phong::setGiaCoBan(giaCB);
                    PhongVIP::setPhiDichVuVIP(phiVIP);
                }
                fin.close();
            }
        }

        static void ghiCauHinhGia(const string& fileConfig = "data/CauHinh.txt") {
            ofstream fout(fileConfig);
            if (fout.is_open()) {
                fout << fixed << setprecision(0) 
                    << Phong::getGiaCoBan() << " " 
                    << PhongVIP::getPhiDichVuVIP() << "\n";
                fout.close();
            }
        }

        void themPhong () {
            int type;
            Phong *p = nullptr;
            cout << "Loai phong (1 - Phong Chuan | 2 - Phong Vip:)";
            cin >> type;
            if (type == 1)
                p = new PhongChuan();
            else if (type == 2)
                p = new PhongVIP();
            else {
                cout << "[ERROR] Loai phong khong hop le!";
                return;
            }
            
            p->nhapThongTin();

            if (timTheoMa(p->getMaPhong()) != nullptr) {
                cout << "[ERROR] Ma phong da ton tai! Vui long nhap ma phong khac.";
                delete p;
                return;
            }
            danhSachPhong.push_back(p);
            chiMucMaPhong.insert(p->getMaPhong(), p);
            ghiFile();
            cout << "[INFO] Them phong moi thanh cong!";
        }

        Phong* timTheoMa(const string& ma) {
            return chiMucMaPhong.search(ma);
        }

        void xoaPhong (string ma) {
            Node<Phong*>* cur = danhSachPhong.getHead();
            while (cur != nullptr) {
                if (cur->data->getMaPhong() == ma) {
                    if (cur->data->getTrangThai()) {
                        cout << "[ERROR] Khong the xoa: Phong dang co nguoi thue!\n";
                        return;
                    }
                    chiMucMaPhong.remove(ma);
                    delete cur->data;
                    danhSachPhong.remove(cur);
                    ghiFile();
                    cout << "[INFO] Xoa phong thanh cong!\n";
                    return;
                }
                cur = cur->next;
            }
            cout << "[ERROR] Khong tim thay phong can xoa!\n";
        }

        void hienThiDanhSach () {
            cout << string(80, '-') << "\n";
            cout << left << setw(10) << "Ma Phong" 
                << setw(10) << "Loai" 
                << setw(12) << "Dien Tich" 
                << setw(15) << "Gia Phong" 
                << setw(12) << "Trang Thai" << "\n";
            cout << string(80, '-') << "\n";

            Node<Phong*> *cur = danhSachPhong.getHead();
            while (cur != nullptr) {
                cur->data->xuatThongTin();
                cur = cur->next;
            }
            cout << string(80, '-') << "\n";
        }

        void thongKePhong () {
            int tong = 0, daThue = 0;
            Node <Phong*> *cur = danhSachPhong.getHead();
            while (cur != nullptr) {
                tong++;
                if (cur->data->getTrangThai()) daThue++;
                cur = cur->next;
            }
            cout << "\n--- THONG KE PHONG TRO ---\n";
            cout << "Tong so phong: " << tong << "\n";
            cout << "So phong da thue: " << daThue << "\n";
            cout << "So phong con trong: " << tong - daThue << "\n";
            if (tong > 0) {
                cout << "Ty le lap day: " << fixed << setprecision(2) 
                    << ((double)daThue / tong) * 100.0 << "%\n";
            }
        }

        void sapXepTheoGia (bool tangDan = true) {
            if (tangDan) {
                danhSachPhong.sort([](Phong* const& a, Phong* const& b) {
                    return a->tinhTienPhong() < b->tinhTienPhong();
                });
            } else {
                danhSachPhong.sort([](Phong* const& a, Phong* const& b) {
                    return a->tinhTienPhong() > b->tinhTienPhong();
                });
            }
        }

        void docFile() {
            ifstream fin(fileName);
            if (!fin.is_open()) return;

            string line;
            while (getline(fin, line)) {
                line = trimString(line);
                if (line.empty()) continue;

                stringstream ss(line);
                string loai, maP, dtStr, ttStr;
                getline(ss, loai, '|');
                getline(ss, maP, '|');
                getline(ss, dtStr, '|');
                getline(ss, ttStr, '|');

                if (chiMucMaPhong.search(maP) != nullptr) {
                    cerr << "[CANH BAO] Bo qua phong bi trung ma trong file: " << maP << "\n";
                    continue;
                }

                double dt = safeStod(dtStr);
                bool tt = (trimString(ttStr) == "1");

                Phong* p = nullptr;
                if (loai == "CHUAN") p = new PhongChuan(maP, dt, tt);
                else if (loai == "VIP") p = new PhongVIP(maP, dt, tt);

                if (p != nullptr) {
                    danhSachPhong.push_back(p);
                    chiMucMaPhong.insert(maP, p);
                }
            }
            fin.close();
        }

        void ghiFile() {
            if (danhSachPhong.getHead() == nullptr) {
                return;
            }
            ofstream fout(fileName);
            if (!fout.is_open()) {
                cerr << "[LOI GHI TEP] Khong the mo: [" << fileName << "]\n";
                cerr << "Ma loi he thong (errno): " << strerror(errno) << "\n";
                return;
            }
            Node<Phong*>* cur = danhSachPhong.getHead();
            while (cur != nullptr) {
                fout << cur->data->toFileString() << "\n";
                cur = cur->next;
            }
            fout.close();
        }

        void capNhatBangGia() {
            cout << "\n--- CAI DAT BANG GIA HE THONG ---\n";
            cout << "Gia co ban hien tai: " << fixed << setprecision(0) << Phong::getGiaCoBan() << " VND\n";
            cout << "Phu phi VIP hien tai: " << fixed << setprecision(0) << PhongVIP::getPhiDichVuVIP() << " VND\n";
            cout << "---------------------------------\n";

            double giaMoi, phiMoi;
            cout << "Nhap gia co ban moi (VND): ";
            cin >> giaMoi;
            cout << "Nhap phu phi VIP moi (VND): ";
            cin >> phiMoi;

            if (giaMoi > 0 && phiMoi >= 0) {
                Phong::setGiaCoBan(giaMoi);
                PhongVIP::setPhiDichVuVIP(phiMoi);
                ghiCauHinhGia();
                cout << "=> Cap nhat bang gia toan he thong thanh cong!\n";
            } else {
                cout << "Loi: Gia tien khong hop le!\n";
            }
        }

        bool suaDienTichPhong(const string& maPhong, double dienTichMoi) {
            if (dienTichMoi <= 0) return false;
            
            Phong* p = chiMucMaPhong.search(maPhong);
            if (p == nullptr) return false;

            p->setDienTich(dienTichMoi);
            ghiFile();
            return true;
        }

        bool suaMaPhong(const string& maCu, const string& maMoi) {
            if (maMoi.empty() || maCu == maMoi) return false;
            
            if (chiMucMaPhong.search(maMoi) != nullptr) return false;

            Phong* p = chiMucMaPhong.search(maCu);
            if (p == nullptr) return false;

            if (p->getTrangThai()) {
                cerr << "[LOI] Phong dang co nguoi thue, khong the sua ma!\n";
                return false;
            }

            chiMucMaPhong.remove(maCu);
            p->setMaPhong(maMoi);
            chiMucMaPhong.insert(maMoi, p); 

            ghiFile();
            return true;
        }

        DoublyLinkedList<Phong*> locPhong(const Criteria& c) const {
            DoublyLinkedList<Phong*> ketQua;
            Node<Phong*>* cur = danhSachPhong.getHead();
            while (cur != nullptr) {
                if (Phong::matchCriteria(cur->data, c)) {
                    ketQua.push_back(cur->data);
                }
                cur = cur->next;
            }
            return ketQua;
        }

        void menuLocPhong() {
            Criteria c;
            cout << "\n--- TIM KIEM & LOC PHONG NANG CAO ---\n";
            cout << "(Nhap -1 hoac bo trong neu khong muon loc theo tieu chi do)\n";

            // 1. Nhập mã phòng: Dùng getline trực tiếp
            cout << "Nhap ma phong can tim (hoac Enter de bo qua): ";
            getline(cin, c.maPhong);

            // 2. Nhập các tiêu chí số
            cout << "Nhap khoang gia tu (VND, -1 de bo qua): ";
            cin >> c.minGia;
            cout << "Nhap den gia (VND, -1 de bo qua): ";
            cin >> c.maxGia;

            cout << "Nhap dien tich toi thieu (m2, -1 de bo qua): ";
            cin >> c.minDienTich;
            cout << "Nhap dien tich toi da (m2, -1 de bo qua): ";
            cin >> c.maxDienTich;

            cout << "Trang thai phong (-1: Tat ca, 0: Trong, 1: Da thue): ";
            cin >> c.trangThai;

            // QUAN TRỌNG: Dọn sạch ký tự '\n' còn sót lại sau lệnh cin >> c.trangThai
            cin.ignore(10000, '\n');

            // 3. Thực hiện lọc
            DoublyLinkedList<Phong*> ketQua = locPhong(c);

            // 4. In kết quả
            cout << "\n=> KET QUA LOC DU LIEU:\n";
            if (ketQua.getHead() == nullptr) {
                cout << "Khong tim thay phong nao thoa man tieu chi!\n";
            } else {
                Node<Phong*>* cur = ketQua.getHead();
                while (cur != nullptr) {
                    cur->data->xuatThongTin();
                    cur = cur->next;
                }
            }
        }

        void menuSuaPhong() {
            int opt = 0;
            string maP;
            cout << "\n--- CHUC NANG SUA THONG TIN PHONG ---\n";
            cout << "1. Sua dien tich phong\n";
            cout << "2. Doi ma phong (Chi phong chua thue)\n";
            cout << "0. Quay lai\n";
            cout << "Lua chon: ";
            if (!(cin >> opt)) {
                cin.clear();
                cin.ignore(10000, '\n');
                return;
            }
            cin.ignore(10000, '\n');

            if (opt == 1) {
                cout << "Nhap ma phong can sua: ";
                getline(cin, maP);
                cout << "Nhap dien tich moi: ";
                double dtMoi;
                if (cin >> dtMoi) {
                    cin.ignore(10000, '\n');
                    if (suaDienTichPhong(maP, dtMoi)) {
                        cout << "[THANH CONG] Da cap nhat dien tich va luu file!\n";
                    } else {
                        cout << "[THAT BAI] Khong tim thay phong hoac dien tich khong hop le!\n";
                    }
                }
            } else if (opt == 2) {
                string maMoi;
                cout << "Nhap ma phong hien tai: ";
                getline(cin, maP);
                cout << "Nhap ma phong moi: ";
                getline(cin, maMoi);
                if (suaMaPhong(maP, maMoi)) {
                    cout << "[THANH CONG] Da doi ma phong va cap nhat chi muc BST!\n";
                } else {
                    cout << "[THAT BAI] Phong dang co nguoi thue hoac ma moi da ton tai!\n";
                }
            }
        }

        void resetTrangThaiTatCa(bool trangThai = false)
        {
            Node<Phong *> *cur = danhSachPhong.getHead(); // Đổi 'danhSachPhong' thành tên biến list thật trong class của bạn nếu khác
            while (cur != nullptr)
            {
                cur->data->setTrangThai(trangThai);
                cur = cur->next;
            }
        }
};
#endif