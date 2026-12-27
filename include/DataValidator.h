#ifndef DATAVALIDATOR_H
#define DATAVALIDATOR_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include "BSTIndex.h"
#include "Utils.h"
#include "UIUtils.h"

using namespace std;

class DataValidator {
private:
    // Đếm số lượng ký tự phân cách '|' trên một dòng
    static int demDauPhanCach(const string& line) {
        int count = 0;
        for (char c : line) {
            if (c == '|') count++;
        }
        return count;
    }

    // So sánh ngày bắt đầu <= ngày kết thúc (dd/mm/yyyy)
    static bool soSanhNgay(const string& ngayBD, const string& ngayKT) {
        if (!isValidDateFormat(ngayBD) || !isValidDateFormat(ngayKT)) return false;
        string s1 = ngayBD.substr(6, 4) + ngayBD.substr(3, 2) + ngayBD.substr(0, 2);
        string s2 = ngayKT.substr(6, 4) + ngayKT.substr(3, 2) + ngayKT.substr(0, 2);
        return s1 <= s2;
    }

public:
    // =========================================================================
    // 1. KIỂM ĐỊNH TỆP Phong.txt: LoaiPhong|MaPhong|DienTich|TrangThai
    // =========================================================================
    static bool validateFilePhong(const string& path, BSTIndex<void*>& dsMaPhong) {
        ifstream fin(path);
        if (!fin.is_open()) return true; // File chưa có coi như rỗng, không sập app

        string line;
        int dong = 0;
        while (getline(fin, line)) {
            dong++;
            line = trimString(line);
            if (line.empty()) continue;

            // Kiểm tra phân cách: 4 trường -> đúng 3 dấu '|'
            int soDauGach = demDauPhanCach(line);
            if (soDauGach != 3) {
                cerr << UI::RED << "[VALIDATE Phong.txt] Dong " << dong 
                     << ": Sai so luong truong du lieu (Phat hien " << soDauGach << "/3 dau '|')!\n" << UI::RESET;
                fin.close();
                return false;
            }

            stringstream ss(line);
            string loai, maP, dtStr, ttStr;
            getline(ss, loai, '|');
            getline(ss, maP, '|');
            getline(ss, dtStr, '|');
            getline(ss, ttStr, '|');

            loai = trimString(loai);
            maP = trimString(maP);
            dtStr = trimString(dtStr);
            ttStr = trimString(ttStr);

            // Bắt lỗi ô rỗng ||
            if (loai.empty() || maP.empty() || dtStr.empty() || ttStr.empty()) {
                cerr << UI::RED << "[VALIDATE Phong.txt] Dong " << dong 
                     << ": Co truong bat buoc bi de trong (xuat hien '||')!\n" << UI::RESET;
                fin.close();
                return false;
            }

            if (loai != "CHUAN" && loai != "VIP") {
                cerr << UI::RED << "[VALIDATE Phong.txt] Dong " << dong 
                     << ": Loai phong phai la CHUAN hoac VIP ('" << loai << "')!\n" << UI::RESET;
                fin.close();
                return false;
            }

            if (!isPositiveDouble(dtStr)) {
                cerr << UI::RED << "[VALIDATE Phong.txt] Dong " << dong 
                     << ": Dien tich phai la so thuc > 0 ('" << dtStr << "')!\n" << UI::RESET;
                fin.close();
                return false;
            }

            if (!isBinaryStatus(ttStr)) {
                cerr << UI::RED << "[VALIDATE Phong.txt] Dong " << dong 
                     << ": Trang thai phong phai la 0 hoac 1 ('" << ttStr << "')!\n" << UI::RESET;
                fin.close();
                return false;
            }

            // Chống trùng khóa chính: Mã phòng
            if (dsMaPhong.search(maP) != nullptr) {
                cerr << UI::RED << "[VALIDATE Phong.txt] Dong " << dong 
                     << ": Trung khoa chinh Ma phong '" << maP << "'!\n" << UI::RESET;
                fin.close();
                return false;
            }
            dsMaPhong.insert(maP, (void*)1);
        }
        fin.close();
        return true;
    }

    // =========================================================================
    // 2. KIỂM ĐỊNH TỆP NguoiThue.txt:
    // MaKH|HoTen|CCCD|SDT|NgaySinh|QueQuan|IsActive (7 trường -> 6 dấu '|')
    // =========================================================================
    static bool validateFileNguoiThue(const string& pathKH, BSTIndex<void*>& dsMaKH) {
        ifstream fin(pathKH);
        if (!fin.is_open()) return true;

        string line;
        int dong = 0;
        BSTIndex<void*> dsCCCD; // Chống trùng CCCD

        while (getline(fin, line)) {
            dong++;
            line = trimString(line);
            if (line.empty()) continue;

            // Kiểm tra phân cách: 7 trường -> bắt buộc đúng 6 dấu '|'
            int soDauGach = demDauPhanCach(line);
            if (soDauGach < 6) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong 
                     << ": Thieu dau phan cach '|' (Chi co " << soDauGach << "/6 dau '|', kiem tra lai truong Que quan/Tinh thanh)!\n" << UI::RESET;
                fin.close();
                return false;
            }
            if (soDauGach > 6) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong 
                     << ": Du thua dau phan cach '|' (" << soDauGach << "/6 dau '|')!\n" << UI::RESET;
                fin.close();
                return false;
            }

            stringstream ss(line);
            string maKH, hoTen, cccd, sdt, ngaySinh, queQuan, activeStr;

            getline(ss, maKH, '|');
            getline(ss, hoTen, '|');
            getline(ss, cccd, '|');
            getline(ss, sdt, '|');
            getline(ss, ngaySinh, '|');
            getline(ss, queQuan, '|');
            getline(ss, activeStr, '|');

            maKH = trimString(maKH);
            hoTen = trimString(hoTen);
            cccd = trimString(cccd);
            sdt = trimString(sdt);
            ngaySinh = trimString(ngaySinh);
            queQuan = trimString(queQuan);
            activeStr = trimString(activeStr);

            // Bắt rỗng từng trường cụ thể (Đặc biệt chặn đứng || ở queQuan)
            if (maKH.empty()) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": Ma khach hang khong duoc de trong!\n" << UI::RESET;
                fin.close(); return false;
            }
            if (hoTen.empty()) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": Ho ten khach hang khong duoc de trong!\n" << UI::RESET;
                fin.close(); return false;
            }
            if (cccd.empty()) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": CCCD khong duoc de trong!\n" << UI::RESET;
                fin.close(); return false;
            }
            if (sdt.empty()) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": So dien thoai khong duoc de trong!\n" << UI::RESET;
                fin.close(); return false;
            }
            if (ngaySinh.empty()) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": Ngay sinh khong duoc de trong!\n" << UI::RESET;
                fin.close(); return false;
            }
            if (queQuan.empty()) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": Que quan/tinh thanh khong duoc de trong (xuat hien '||')!\n" << UI::RESET;
                fin.close(); return false;
            }
            if (activeStr.empty()) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": Trang thai isActive khong duoc de trong!\n" << UI::RESET;
                fin.close(); return false;
            }

            // Chống trùng khóa chính (Mã khách hàng)
            if (dsMaKH.search(maKH) != nullptr) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": Trung khoa chinh Ma KH '" << maKH << "'!\n" << UI::RESET;
                fin.close(); return false;
            }

            // Kiểm tra định dạng số CCCD (12 chữ số) và chống trùng lặp
            if (!isNumericString(cccd, 12, 12)) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": CCCD [" << cccd << "] phai gom dung 12 chu so!\n" << UI::RESET;
                fin.close(); return false;
            }
            if (dsCCCD.search(cccd) != nullptr) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": Trung lap CCCD '" << cccd << "' voi mot khach khac!\n" << UI::RESET;
                fin.close(); return false;
            }

            // Kiểm tra SĐT (10 số, bắt đầu bằng 0)
            if (!isNumericString(sdt, 10, 10) || sdt[0] != '0') {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": SDT [" << sdt << "] phai co 10 chu so va bat dau bang '0'!\n" << UI::RESET;
                fin.close(); return false;
            }

            // Kiểm tra định dạng ngày sinh
            if (!isValidDateFormat(ngaySinh)) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": Ngay sinh [" << ngaySinh << "] sai dinh dang (dd/mm/yyyy)!\n" << UI::RESET;
                fin.close(); return false;
            }

            // Cờ nhị phân isActive (0 hoặc 1)
            if (!isBinaryStatus(activeStr)) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dong " << dong << ": isActive phai la 0 hoac 1 ('" << activeStr << "')!\n" << UI::RESET;
                fin.close(); return false;
            }

            // Kiểm tra mã khách hàng có dạng KH+số hay không.
            if (!isValidCodeWithPrefix(maKH, "KH", 1, 6)) {
                cerr << UI::RED << "[VALIDATE NguoiThue.txt] Dòng " << dong 
                    << ": Mã KH [" << maKH << "] sai định dạng (phải bắt đầu bằng 'KH' theo sau là chữ số, ví dụ: KH01)!\n" << UI::RESET;
                fin.close();
                return false;
            }

            dsMaKH.insert(maKH, (void*)1);
            dsCCCD.insert(cccd, (void*)1);
        }
        fin.close();
        return true;
    }

    // =========================================================================
    // 3. KIỂM ĐỊNH TỆP HopDong.txt:
    // MaHopDong|MaPhong|MaKhachHang|NgayBatDau|NgayHetHan|TienCoc
    // =========================================================================
    static bool validateFileHopDong(const string &pathHD,
                                    const BSTIndex<void *> &dsMaPhong,
                                    const BSTIndex<void *> &dsMaKH)
    {
        ifstream fin(pathHD);
        if (!fin.is_open())
            return true;

        string line;
        int dong = 0;
        BSTIndex<void *> dsMaHD;

        while (getline(fin, line))
        {
            dong++;
            line = trimString(line);
            if (line.empty())
                continue;

            int soDauGach = demDauPhanCach(line);
            if (soDauGach != 5)
            {
                cerr << UI::RED << "[VALIDATE HopDong.txt] Dong " << dong
                     << ": Sai so luong truong du lieu (Phat hien " << soDauGach << "/5 dau '|')!\n"
                     << UI::RESET;
                fin.close();
                return false;
            }

            stringstream ss(line);
            string maHD, maP, maKH, nBD, nHH, activeStr;

            getline(ss, maHD, '|');
            getline(ss, maP, '|');
            getline(ss, maKH, '|');
            getline(ss, nBD, '|');
            getline(ss, nHH, '|');
            getline(ss, activeStr, '|');

            maHD = trimString(maHD);
            maP = trimString(maP);
            maKH = trimString(maKH);
            nBD = trimString(nBD);
            nHH = trimString(nHH);
            activeStr = trimString(activeStr);

            if (maHD.empty() || maP.empty() || maKH.empty() || nBD.empty() || nHH.empty() || activeStr.empty())
            {
                cerr << UI::RED << "[VALIDATE HopDong.txt] Dong " << dong << ": Thieu truong thong tin bat buoc (xuat hien '||')!\n"
                     << UI::RESET;
                fin.close();
                return false;
            }

            // Chống trùng khóa chính: Mã Hợp Đồng
            if (dsMaHD.search(maHD) != nullptr)
            {
                cerr << UI::RED << "[VALIDATE HopDong.txt] Dong " << dong << ": Trung khoa chinh Ma hop dong '" << maHD << "'!\n"
                     << UI::RESET;
                fin.close();
                return false;
            }

            // Kiểm tra toàn vẹn khóa ngoại (Foreign Key)
            if (dsMaPhong.search(maP) == nullptr)
            {
                cerr << UI::RED << "[VALIDATE HopDong.txt] Dong " << dong << ": Khoa ngoai Ma phong [" << maP << "] khong ton tai!\n"
                     << UI::RESET;
                fin.close();
                return false;
            }
            if (dsMaKH.search(maKH) == nullptr)
            {
                cerr << UI::RED << "[VALIDATE HopDong.txt] Dong " << dong << ": Khoa ngoai Ma KH [" << maKH << "] khong ton tai!\n"
                     << UI::RESET;
                fin.close();
                return false;
            }

            // Kiểm tra logic thời gian
            if (!isValidDateFormat(nBD) || !isValidDateFormat(nHH))
            {
                cerr << UI::RED << "[VALIDATE HopDong.txt] Dong " << dong << ": Dinh dang ngay thang phai la dd/mm/yyyy!\n"
                     << UI::RESET;
                fin.close();
                return false;
            }
            if (!soSanhNgay(nBD, nHH))
            {
                cerr << UI::RED << "[VALIDATE HopDong.txt] Dong " << dong << ": Ngay bat dau [" << nBD << "] phai truoc hoac bang ngay het han [" << nHH << "]!\n"
                     << UI::RESET;
                fin.close();
                return false;
            }

            // Cờ nhị phân TrangThai (0 hoặc 1)
            if (!isBinaryStatus(activeStr))
            {
                cerr << UI::RED << "[VALIDATE HopDong.txt] Dong " << dong << ": Trang thai hop dong phai la 0 hoac 1 ('" << activeStr << "')!\n"
                     << UI::RESET;
                fin.close();
                return false;
            }

            // Kiểm tra định dạng của mã hợp đồng HDg+số
            if (!isValidCodeWithPrefix(maHD, "HDg", 1, 6))
            {
                cerr << UI::RED << "[VALIDATE HopDong.txt] Dòng " << dong
                     << ": Mã hợp đồng [" << maHD << "] sai định dạng (phải bắt đầu bằng 'HDg' theo sau là chữ số, ví dụ: HDg01)!\n"
                     << UI::RESET;
                fin.close();
                return false;
            }

            dsMaHD.insert(maHD, (void *)1);
        }
        fin.close();
        return true;
    }

    // =========================================================================
    // 4. KIỂM ĐỊNH TỆP HoaDon.txt:
    // MaHD|ThangNam|MaPhong|SoDienCu|SoDienMoi|SoNuocCu|SoNuocMoi|TrangThaiThanhToan
    // =========================================================================
    static bool validateFileHoaDon(const string& pathHD, const BSTIndex<void*>& dsMaPhong) {
        ifstream fin(pathHD);
        if (!fin.is_open()) return true;

        string line;
        int dong = 0;
        BSTIndex<void*> dsMaHD;

        while (getline(fin, line)) {
            dong++;
            line = trimString(line);
            if (line.empty()) continue;

            // Kiểm tra định dạng phân cách qua UIUtils
            char kyTuSai = '\0';
            if (!UI::kiemTraPhanCachHopLe(line, kyTuSai)) {
                cerr << UI::RED << "[VALIDATE HoaDon.txt] Dong " << dong 
                     << ": Dinh dang phan cach khong hop le (phat hien '" << kyTuSai << "')!\n" << UI::RESET;
                fin.close(); return false;
            }

            int soDauGach = demDauPhanCach(line);
            if (soDauGach != 7) {
                cerr << UI::RED << "[VALIDATE HoaDon.txt] Dong " << dong 
                     << ": Sai so luong truong du lieu (Phat hien " << soDauGach << "/7 dau '|')!\n" << UI::RESET;
                fin.close(); return false;
            }

            stringstream ss(line);
            string maHD, thangNam, maP;
            string dienCuStr, dienMoiStr, nuocCuStr, nuocMoiStr, daThanhToanStr;

            getline(ss, maHD, '|');
            getline(ss, thangNam, '|');
            getline(ss, maP, '|');
            getline(ss, dienCuStr, '|');
            getline(ss, dienMoiStr, '|');
            getline(ss, nuocCuStr, '|');
            getline(ss, nuocMoiStr, '|');
            getline(ss, daThanhToanStr, '|');

            maHD = trimString(maHD);
            thangNam = trimString(thangNam);
            maP = trimString(maP);
            dienCuStr = trimString(dienCuStr);
            dienMoiStr = trimString(dienMoiStr);
            nuocCuStr = trimString(nuocCuStr);
            nuocMoiStr = trimString(nuocMoiStr);
            daThanhToanStr = trimString(daThanhToanStr);

            if (maHD.empty() || thangNam.empty() || maP.empty() || dienCuStr.empty() ||
                dienMoiStr.empty() || nuocCuStr.empty() || nuocMoiStr.empty() || daThanhToanStr.empty()) {
                cerr << UI::RED << "[VALIDATE HoaDon.txt] Dong " << dong << ": Co truong chi so bi de trong (xuat hien '||')!\n" << UI::RESET;
                fin.close(); return false;
            }

            // Chống trùng khóa chính: Mã Hóa Đơn
            if (dsMaHD.search(maHD) != nullptr) {
                cerr << UI::RED << "[VALIDATE HoaDon.txt] Dong " << dong << ": Trung khoa chinh Ma hoa don '" << maHD << "'!\n" << UI::RESET;
                fin.close(); return false;
            }

            // Kiểm tra định dạng kỳ thanh toán mm/yyyy
            if (!isValidMonthYearFormat(thangNam)) {
                cerr << UI::RED << "[VALIDATE HoaDon.txt] Dong " << dong 
                     << ": Ky thanh toan [" << thangNam << "] sai dinh dang (yeu cau mm/yyyy)!\n" << UI::RESET;
                fin.close(); return false;
            }

            // Khóa ngoại: Mã phòng phải tồn tại
            if (dsMaPhong.search(maP) == nullptr) {
                cerr << UI::RED << "[VALIDATE HoaDon.txt] Dong " << dong 
                     << ": Khoa ngoai Ma phong [" << maP << "] khong ton tai!\n" << UI::RESET;
                fin.close(); return false;
            }

            // Kiểm tra số học chỉ số điện nước: không âm và mới >= cũ
            if (!isNonNegativeDouble(dienCuStr) || !isNonNegativeDouble(dienMoiStr) ||
                !isNonNegativeDouble(nuocCuStr) || !isNonNegativeDouble(nuocMoiStr)) {
                cerr << UI::RED << "[VALIDATE HoaDon.txt] Dong " << dong << ": Chi so dien/nuoc phai la so khong am!\n" << UI::RESET;
                fin.close(); return false;
            }
            if (stod(dienMoiStr) < stod(dienCuStr) || stod(nuocMoiStr) < stod(nuocCuStr)) {
                cerr << UI::RED << "[VALIDATE HoaDon.txt] Dong " << dong 
                     << ": Chi so dien/nuoc moi phai lon hon hoac bang chi so cu!\n" << UI::RESET;
                fin.close(); return false;
            }

            // Trạng thái thanh toán: 0 hoặc 1
            if (!isBinaryStatus(daThanhToanStr)) {
                cerr << UI::RED << "[VALIDATE HoaDon.txt] Dong " << dong 
                     << ": Trang thai thanh toan phai la 0 hoac 1 ('" << daThanhToanStr << "')!\n" << UI::RESET;
                fin.close(); return false;
            }

            // Định dạng mã hóa đơn (HD + số)
            if (!isValidCodeWithPrefix(maHD, "HD", 1, 6)) {
                cerr << UI::RED << "[VALIDATE HoaDon.txt] Dòng " << dong 
                    << ": Mã hóa đơn [" << maHD << "] sai định dạng (phải bắt đầu bằng 'HD' theo sau là chữ số, ví dụ: HD01)!\n" << UI::RESET;
                fin.close();
                return false;
            }

            dsMaHD.insert(maHD, (void*)1);
        }
        fin.close();
        return true;
    }

    // =========================================================================
    // 5. BỘ ĐIỀU PHỐI KIỂM ĐỊNH TOÀN BỘ HỆ THỐNG TRƯỚC KHI KHỞI ĐỘNG
    // =========================================================================
    static bool validateToanBoHeThong(const string& pathPhong, 
                                      const string& pathKH, 
                                      const string& pathHD, 
                                      const string& pathHoaDon) {
        BSTIndex<void*> dsMaPhong;
        BSTIndex<void*> dsMaKH;

        // Kiểm tra tuần tự theo thứ tự phụ thuộc khóa ngoại
        if (!validateFilePhong(pathPhong, dsMaPhong)) return false;
        if (!validateFileNguoiThue(pathKH, dsMaKH)) return false;
        if (!validateFileHopDong(pathHD, dsMaPhong, dsMaKH)) return false;
        if (!validateFileHoaDon(pathHoaDon, dsMaPhong)) return false;

        return true;
    }
};

#endif