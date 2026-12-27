#ifndef QUANLYKHACHTHUE_H
#define QUANLYKHACHTHUE_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include "Template.h"
#include "NGUOITHUE.h"
#include "HOPDONG.h"
#include "QUANLYPHONG.h"
#include "BSTIndex.h"
#include "UIUtils.h"
#include "QUANLYHOADON.h"

using namespace std;

class QuanLyKhachThue
{
private:
    DoublyLinkedList<NguoiThue *> danhSachKhach;
    DoublyLinkedList<HopDong *> danhSachHopDong;

    BSTIndex<NguoiThue *> chiMucMaKhach;
    BSTIndex<HopDong *> chiMucHopDongTheoPhong; // Chi luu hop dong dang hieu luc (isActive == true)

    QuanLyPhong &qlp;
    string fileKhach = "data/NguoiThue.txt";
    string fileHopDong = "data/HopDong.txt";

public:
    QuanLyKhachThue(QuanLyPhong &qlPhong) : qlp(qlPhong)
    {
        docFileKhach();
        docFileHopDong();

        dongBoDuLieu();
    }

    ~QuanLyKhachThue()
    {
        ghiFileKhach();
        ghiFileHopDong();

        Node<NguoiThue *> *curKhach = danhSachKhach.getHead();
        while (curKhach != nullptr)
        {
            delete curKhach->data;
            curKhach = curKhach->next;
        }

        Node<HopDong *> *curHD = danhSachHopDong.getHead();
        while (curHD != nullptr)
        {
            delete curHD->data;
            curHD = curHD->next;
        }
    }

    NguoiThue *timKhachTheoMa(const string &maKH)
    {
        return chiMucMaKhach.search(maKH);
    }

    HopDong *timHopDongTheoPhong(const string &maPhong)
    {
        return chiMucHopDongTheoPhong.search(maPhong);
    }

    void docFileKhach()
    {
        ifstream fin(fileKhach);
        if (!fin.is_open())
            return;

        string line;
        while (getline(fin, line))
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string maKH, ten, id, phone, ns, qq, activeStr;

            getline(ss, maKH, '|');
            getline(ss, ten, '|');
            getline(ss, id, '|');
            getline(ss, phone, '|');
            getline(ss, ns, '|');
            getline(ss, qq, '|');
            getline(ss, activeStr, '|');

            bool active = (activeStr.empty() || activeStr == "1");
            NguoiThue *khachMoi = new NguoiThue(ten, id, phone, ns, qq, maKH, active);
            danhSachKhach.push_back(khachMoi);
            chiMucMaKhach.insert(maKH, khachMoi);
        }
        fin.close();
    }

    void ghiFileKhach()
    {
        if (danhSachKhach.getHead() == nullptr)
        {
            return;
        }
        ofstream fout(fileKhach);
        if (!fout.is_open())
            return;

        Node<NguoiThue *> *cur = danhSachKhach.getHead();
        while (cur != nullptr)
        {
            fout << cur->data->toFileString() << "\n";
            cur = cur->next;
        }
        fout.close();
    }

    void docFileHopDong()
    {
        ifstream fin(fileHopDong);
        if (!fin.is_open())
            return;

        string line;
        while (getline(fin, line))
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string maHD, maP, maKH, nBD, nHH, activeStr;

            getline(ss, maHD, '|');
            getline(ss, maP, '|');
            getline(ss, maKH, '|');
            getline(ss, nBD, '|');
            getline(ss, nHH, '|');
            getline(ss, activeStr, '|');

            bool active = (trimString(activeStr) != "0");
            HopDong *hd = new HopDong(maHD, maP, maKH, nBD, nHH, active);
            danhSachHopDong.push_back(hd);

            // Chi lap chi muc phong cho hop dong dang hieu luc
            if (active)
            {
                chiMucHopDongTheoPhong.insert(maP, hd);
            }
        }
        fin.close();
    }

    void ghiFileHopDong()
    {
        if (danhSachHopDong.getHead() == nullptr)
        {
            return;
        }
        ofstream fout(fileHopDong);
        if (!fout.is_open())
            return;

        Node<HopDong *> *cur = danhSachHopDong.getHead();
        while (cur != nullptr)
        {
            fout << cur->data->toFileString() << "\n";
            cur = cur->next;
        }
        fout.close();
    }

    void baoHopDongSapHetHan(int soNgayCanhBao = 30, const string &ngayHienTai = "")
    {
        cout << "\n"
             << UI::CYAN << UI::BOLD
             << "==================================================================================\n"
             << "      CANH BAO HOP DONG SAP HET HAN TRONG VONG " << soNgayCanhBao << " NGAY TOI\n"
             << "==================================================================================\n"
             << UI::RESET;

        int dem = 0;
        Node<HopDong *> *cur = danhSachHopDong.getHead();

        while (cur != nullptr)
        {
            HopDong *hd = cur->data;
            if (!hd->getIsActive())
            {
                cur = cur->next;
                continue;
            }

            int conLai = tinhSoNgayConLai(hd->getNgayHetHan(), ngayHienTai);

            if (conLai >= 0 && conLai <= soNgayCanhBao)
            {
                dem++;
                NguoiThue *khach = timKhachTheoMa(hd->getMaKhachHang());

                cout << " " << dem << ". Ma HDg: " << UI::BOLD << hd->getMaHopDong() << UI::RESET
                     << " | Phong: " << hd->getMaPhong()
                     << " | Khach: " << (khach ? khach->getHoTen() : hd->getMaKhachHang())
                     << " | SDT: " << (khach ? khach->getSDT() : "N/A")
                     << " | Het han: " << hd->getNgayHetHan();

                if (conLai == 0)
                {
                    cout << UI::RED << " [HET HAN HOM NAY]" << UI::RESET << "\n";
                }
                else if (conLai <= 7)
                {
                    cout << UI::RED << " [Con " << conLai << " ngay - GAP]" << UI::RESET << "\n";
                }
                else
                {
                    cout << UI::YELLOW << " [Con " << conLai << " ngay]" << UI::RESET << "\n";
                }
            }
            cur = cur->next;
        }

        if (dem == 0)
        {
            cout << UI::GREEN << " >> Khong co hop dong nao sap het han trong "
                 << soNgayCanhBao << " ngay toi.\n"
                 << UI::RESET;
        }
        else
        {
            cout << "----------------------------------------------------------------------------------\n"
                 << " Tong cong: " << dem << " hop dong can lien he gia han hoac chuan bi thanh ly.\n";
        }
    }

    void dongBoDuLieu()
    {
        string ngayHienTai;
        do
        {
            cout << "Nhap ngay hom nay (dd/mm/yyyy) de he thong dong bo: ";
            getline(cin, ngayHienTai);
            ngayHienTai = trimString(ngayHienTai);
            if (!isValidDateFormat(ngayHienTai))
            {
                cout << UI::RED << "[LOI] Dinh dang ngay khong hop le! Vui long nhap dung dd/mm/yyyy.\n"
                     << UI::RESET;
            }
        } while (!isValidDateFormat(ngayHienTai));
        cout << "======================================================\n\n";

        int homNay = UI::parseDate(ngayHienTai);

        // 1. Reset trang thai Phong va Khach truoc khi dong bo
        qlp.resetTrangThaiTatCa(false);

        Node<NguoiThue *> *curKhach = danhSachKhach.getHead();
        while (curKhach != nullptr)
        {
            curKhach->data->setIsActive(false);
            curKhach = curKhach->next;
        }

        // 2. Duyet HopDong: dong bo 3 bang (HopDong, Phong, NguoiThue)
        bool coThayDoiHD = false;
        Node<HopDong *> *curHD = danhSachHopDong.getHead();
        while (curHD != nullptr)
        {
            // Bo qua cac hop dong da thanh ly (Soft Delete)
            if (!curHD->data->getIsActive())
            {
                curHD = curHD->next;
                continue;
            }

            int ngayBatDau = UI::parseDate(curHD->data->getNgayBatDau());
            int ngayHetHan = UI::parseDate(curHD->data->getNgayHetHan());

            if (ngayBatDau <= homNay && homNay <= ngayHetHan)
            {
                // Hop dong dang hieu luc -> bat trang thai Phong va Khach
                Phong *p = qlp.timTheoMa(curHD->data->getMaPhong());
                NguoiThue *khach = timKhachTheoMa(curHD->data->getMaKhachHang());

                if (p != nullptr)
                    p->setTrangThai(true);
                if (khach != nullptr)
                    khach->setIsActive(true);
            }
            else if (ngayHetHan < homNay)
            {
                // Hop dong da qua han -> tu dong chuyen sang Soft Delete (0) & go khoi BSTIndex
                curHD->data->setIsActive(false);
                chiMucHopDongTheoPhong.remove(curHD->data->getMaPhong());
                coThayDoiHD = true;

                cout << UI::YELLOW << "[DONG BO] Hop dong " << curHD->data->getMaHopDong()
                     << " (Phong " << curHD->data->getMaPhong()
                     << ") da het han (" << curHD->data->getNgayHetHan()
                     << ") -> Tu dong chuyen trang thai ve 0 (Da thanh ly).\n"
                     << UI::RESET;
            }

            curHD = curHD->next;
        }

        // 3. Ghi lai ca 3 tep du lieu
        ghiFileKhach();
        qlp.ghiFile();
        if (coThayDoiHD)
        {
            ghiFileHopDong();
        }

        baoHopDongSapHetHan(30, ngayHienTai);
        cout << "\nNhan Enter de tiep tuc...";
        cin.get();
    }

    void giaHanHopDong(string maHopDong, string ngayHetHanMoi)
    {
        Node<HopDong *> *cur = danhSachHopDong.getHead();
        while (cur != nullptr)
        {
            if (cur->data->getMaHopDong() == maHopDong)
            {
                if (!cur->data->getIsActive())
                {
                    cout << UI::RED << "[LOI] Hop dong nay da thanh ly, khong the gia han!\n"
                         << UI::RESET;
                    return;
                }
                cur->data->setNgayHetHan(ngayHetHanMoi);
                ghiFileHopDong();
                cout << "[THONG BAO] Gia han hop dong thanh cong!\n";
                return;
            }
            cur = cur->next;
        }
        cout << "[LOI] Khong tim thay ma hop dong!\n";
    }

    void dongBoTrangThaiPhong()
    {
        Node<HopDong *> *cur = danhSachHopDong.getHead();
        while (cur != nullptr)
        {
            if (!cur->data->getIsActive())
            {
                cur = cur->next;
                continue;
            }
            Phong *p = qlp.timTheoMa(cur->data->getMaPhong());
            if (p != nullptr && !p->getTrangThai())
            {
                p->setTrangThai(true);
            }
            cur = cur->next;
        }
        qlp.ghiFile();
    }

    void hienThiDanhSachKhach()
    {
        cout << string(80, '-') << "\n";
        cout << "| " << std::left
             << setw(8) << "Ma KH" << " | "
             << setw(20) << "Ho va Ten" << " | "
             << setw(12) << "So CCCD" << " | "
             << setw(12) << "So DT" << " | "
             << setw(10) << "Ngay Sinh" << " | "
             << setw(10) << "Que quan" << " |\n";
        Node<NguoiThue *> *cur = danhSachKhach.getHead();
        while (cur != nullptr)
        {
            cur->data->xuatThongTin();
            cur = cur->next;
        }
        cout << string(80, '-') << "\n";
    }

    void traCuuKhachThue(string tuKhoa)
    {
        cout << "--- KET QUA TRA CUU KHACH HANG ---\n";
        bool thay = false;
        Node<NguoiThue *> *cur = danhSachKhach.getHead();
        while (cur != nullptr)
        {
            if (cur->data->toFileString().find(tuKhoa) != string::npos)
            {
                cur->data->xuatThongTin();
                thay = true;
            }
            cur = cur->next;
        }
        if (!thay)
            cout << "Khong tim thay thong tin phu hop!\n";
    }

    NguoiThue *themKhachHangVoiMa(const string &maCoDinh)
    {
        cout << "\n--- TAO HO SO KHACH HANG MOI CHO MA: " << maCoDinh << " ---\n";
        string hoTen, cccd, sdt, ngaySinh, queQuan;

        cout << "Nhap ho ten: ";
        getline(cin, hoTen);
        hoTen = trimString(hoTen);

        do
        {
            cout << "Nhap CCCD (12 so): ";
            getline(cin, cccd);
            cccd = trimString(cccd);
        } while (!isNumericString(cccd, 12, 12));

        do
        {
            cout << "Nhap SDT (10 so, bat dau bang 0): ";
            getline(cin, sdt);
            sdt = trimString(sdt);
        } while (!isNumericString(sdt, 10, 10) || sdt[0] != '0');

        do
        {
            cout << "Nhap ngay sinh (dd/mm/yyyy): ";
            getline(cin, ngaySinh);
            ngaySinh = trimString(ngaySinh);
        } while (!isValidDateFormat(ngaySinh));

        cout << "Nhap que quan/tinh thanh: ";
        getline(cin, queQuan);
        queQuan = trimString(queQuan);

        NguoiThue *khMoi = new NguoiThue(hoTen, cccd, sdt, ngaySinh, queQuan, maCoDinh, true);
        danhSachKhach.push_back(khMoi);
        chiMucMaKhach.insert(maCoDinh, khMoi);

        ghiFileKhach();
        return khMoi;
    }

    void taoHopDongMoi()
    {
        cout << "--- TAO HOP DONG THUE PHONG ---\n";
        HopDong *hd = new HopDong();
        hd->nhapThongTin();

        Phong *phong = qlp.timTheoMa(hd->getMaPhong());
        if (phong == nullptr)
        {
            cout << "[LOI] Khong tim thay ma phong nay!\n";
            delete hd;
            return;
        }

        if (phong->getTrangThai() == true)
        {
            cout << "[LOI] Phong nay da co nguoi thue!\n";
            delete hd;
            return;
        }

        NguoiThue *khach = timKhachTheoMa(hd->getMaKhachHang());
        if (khach != nullptr)
        {
            if (khach->getIsActive())
            {
                cout << "[LOI] Khach hang nay dang thue mot phong khac!\n";
                delete hd;
                return;
            }
            else
            {
                cout << "[THONG BAO] Khach hang cu quay lai thue phong: " << khach->getHoTen() << "\n";
                khach->setIsActive(true);
            }
        }
        else
        {
            cout << "\n[THONG BAO] Ma khach hang [" << hd->getMaKhachHang()
                 << "] chua ton tai. Chuyen sang tao ho so khach hang moi!\n";

            khach = themKhachHangVoiMa(hd->getMaKhachHang());

            if (khach == nullptr)
            {
                cout << "[LOI] Tao ho so khach hang that bai! Huy lap hop dong.\n";
                delete hd;
                return;
            }

            cout << "[THANH CONG] Da tao ho so va lien ket Ma KH: " << khach->getMaKhachHang() << " vao hop dong!\n";
        }

        hd->setIsActive(true);
        phong->setTrangThai(true);
        danhSachHopDong.push_back(hd);
        chiMucHopDongTheoPhong.insert(hd->getMaPhong(), hd);

        ghiFileKhach();
        ghiFileHopDong();
        qlp.ghiFile();

        cout << "[THONG BAO] Tao hop dong thanh cong!\n";
    }

    void hienThiDanhSachHD()
    {
        cout << string(90, '-') << "\n";
        cout << "| " << std::left
             << setw(6) << "Ma HD" << " | "
             << setw(4) << "Ma P" << " | "
             << setw(5) << "Ma KH" << " | "
             << setw(10) << "Ngay Ky" << " | "
             << setw(10) << "Het Han" << " | "
             << setw(12) << "Trang Thai" << " |\n";
        Node<HopDong *> *cur = danhSachHopDong.getHead();
        while (cur != nullptr)
        {
            cur->data->xuatThongTin();
            cur = cur->next;
        }
        cout << string(90, '-') << "\n";
    }

    void traCuuHopDongTheoPhong(const string &maPhong)
    {
        cout << "\n--- KET QUA TRA CUU HOP DONG THEO PHONG: " << maPhong << " ---\n";
        HopDong *hd = timHopDongTheoPhong(maPhong);

        if (hd == nullptr)
        {
            cout << "[LOI] Khong tim thay hop dong nao dang hieu luc voi phong '" << maPhong << "' (hoac phong dang trong)!\n";
            return;
        }

        cout << "Ma hop dong    : " << hd->getMaHopDong() << "\n";
        cout << "Ma phong       : " << hd->getMaPhong() << "\n";
        cout << "Ma khach hang  : " << hd->getMaKhachHang() << "\n";
        cout << "Ngay bat dau   : " << hd->getNgayBatDau() << "\n";
        cout << "Ngay het han   : " << hd->getNgayHetHan() << "\n";
        cout << "Trang thai     : " << (hd->getIsActive() ? "Dang hieu luc" : "Da thanh ly") << "\n";

        NguoiThue *khach = timKhachTheoMa(hd->getMaKhachHang());
        if (khach != nullptr)
        {
            cout << "Nguoi dung ten : " << khach->getHoTen() << " (CCCD: " << khach->getCCCD() << ")\n";
        }
    }

    void ketThucHopDong(string maPhong, QuanLyHoaDon &qlhd)
    {
        // 1. Kiểm tra phòng tồn tại và trạng thái phòng
        Phong *phong = qlp.timTheoMa(maPhong);
        if (phong == nullptr)
        {
            cout << UI::RED << "[LOI] Phong " << maPhong << " khong ton tai trong he thong!\n"
                 << UI::RESET;
            return;
        }
        if (!phong->getTrangThai())
        {
            cout << UI::YELLOW << "[THONG BAO] Phong " << maPhong << " hien dang trong, khong co hop dong de tra!\n"
                 << UI::RESET;
            return;
        }

        // 2. Kiểm tra công nợ hóa đơn của phòng này trước khi cho phép trả phòng
        double tongNo = qlhd.tongTienNoPhong(maPhong);
        if (tongNo > 0)
        {
            qlhd.inHoaDonChuaThanhToan(maPhong);
            cout << "\n"
                 << UI::RED << UI::BOLD
                 << "[CHIEU TU TRA PHONG] Phong dang con no tong cong: "
                 << fixed << setprecision(0) << tongNo << " VND.\n"
                 << "=> Yeu cau khach thanh toan het tat ca hoa don truoc khi ket thuc hop dong!\n"
                 << UI::RESET;
            return;
        }

        // 3. Tìm hợp đồng đang hiệu lực của phòng
        HopDong *hd = timHopDongTheoPhong(maPhong);
        if (hd == nullptr || !hd->getIsActive())
        {
            cout << UI::RED << "[LOI] Khong tim thay hop dong dang hieu luc cho phong " << maPhong << "!\n"
                 << UI::RESET;
            return;
        }

        NguoiThue *khach = timKhachTheoMa(hd->getMaKhachHang());

        // 4. Xác nhận trả phòng
        cout << UI::GREEN << "\n[KIEM TRA HOP LE] Phong da thanh toan day du cac khoan tien!\n"
             << UI::RESET;
        if (khach != nullptr)
        {
            cout << "  + Khach thue: " << khach->getHoTen() << " (" << khach->getCCCD() << ")\n";
        }

        cout << UI::YELLOW << "\nXac nhan tra phong va thanh ly hop dong? (y/n): " << UI::RESET;
        char confirm;
        cin >> confirm;
        cin.ignore(10000, '\n');

        if (confirm != 'y' && confirm != 'Y')
        {
            cout << UI::YELLOW << "[HUY] Da huy thao tac tra phong.\n"
                 << UI::RESET;
            return;
        }

        // 5. Cập nhật trạng thái khách, phòng và Soft Delete hợp đồng
        if (khach != nullptr)
        {
            khach->setIsActive(false);
        }
        phong->setTrangThai(false);
        hd->setIsActive(false);
        chiMucHopDongTheoPhong.remove(maPhong); // Go khoi chi muc phong dang hieu luc

        // 6. Ghi lưu lại cả 3 tệp dữ liệu
        ghiFileKhach();
        qlp.ghiFile();
        ghiFileHopDong();

        cout << UI::GREEN << UI::BOLD
             << "\n[THONG BAO] Da tra phong " << maPhong << ", chuyen hop dong sang trang thai Da thanh ly!\n"
             << UI::RESET;
    }

    void lietKeKhachChuaCoHoaDon(const string &thangNam, QuanLyHoaDon &qlhd)
    {
        if (!isValidMonthYearFormat(thangNam))
        {
            cout << UI::RED << "[LOI] Dinh dang thang/nam khong hop le (yeu cau mm/yyyy)!\n"
                 << UI::RESET;
            return;
        }

        BSTIndex<void *> dsDaLap;
        BSTIndex<void *> dsChuaTT;
        qlhd.layDanhSachPhongCoHoaDon(thangNam, dsDaLap, dsChuaTT);

        cout << "\n"
             << UI::CYAN << UI::BOLD
             << "==========================================================================\n"
             << "      DANH SACH PHONG CHUA HOAN TAT HOA DON THANG " << thangNam << "\n"
             << "==========================================================================\n"
             << UI::RESET;

        int dem = 0;
        Node<HopDong *> *cur = danhSachHopDong.getHead();
        while (cur != nullptr)
        {
            HopDong *hd = cur->data;
            if (!hd->getIsActive())
            {
                cur = cur->next;
                continue;
            }

            string maP = hd->getMaPhong();
            bool coHD = (dsDaLap.search(maP) != nullptr);
            bool noTien = (dsChuaTT.search(maP) != nullptr);

            if (!coHD || noTien)
            {
                dem++;
                NguoiThue *khach = timKhachTheoMa(hd->getMaKhachHang());
                cout << " " << dem << ". Phong: " << UI::BOLD << maP << UI::RESET
                     << " | Khach: " << (khach ? khach->getHoTen() : hd->getMaKhachHang())
                     << " | SDT: " << (khach ? khach->getSDT() : "N/A")
                     << " | Trang thai: ";
                if (!coHD)
                {
                    cout << UI::YELLOW << "[CHUA LAP HOA DON]" << UI::RESET << "\n";
                }
                else
                {
                    cout << UI::RED << "[CHUA THANH TOAN]" << UI::RESET << "\n";
                }
            }
            cur = cur->next;
        }

        if (dem == 0)
        {
            cout << UI::GREEN << " >> Tat ca phong dang thue deu da co va thanh toan du hoa don thang "
                 << thangNam << "!\n"
                 << UI::RESET;
        }
        else
        {
            cout << "--------------------------------------------------------------------------\n"
                 << " Tong cong: " << dem << " phong can nhac lap hoa don hoac thu tien.\n";
        }
    }
};
#endif