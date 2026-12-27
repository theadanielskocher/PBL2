#include <iostream>
#include <string>
#include "include/QUANLYPHONG.h"
#include "include/QUANLYKHACHTHUE.h"
#include "include/QUANLYHOADON.h"
#include "include/DataValidator.h"
#include "include/UIUtils.h"

using namespace std;

// Khởi tạo giá trị ban đầu cho các biến static
double Phong::giaCoBan = 1500000;
double PhongVIP::phiDichVuVIP = 500000;

// KIỂM TRA DỮ LIỆU ĐẦU VÀO
bool kiemTraDuLieuDauVao() {
    UI::inTieuDe("KIỂM ĐỊNH TOÀN VẸN DỮ LIỆU (DRY-RUN)");
    
    BSTIndex<void*> dsMaPhong;
    BSTIndex<void*> dsMaKH;

    if (!DataValidator::validateFilePhong("data/Phong.txt", dsMaPhong)) {
        cerr << UI::RED << "[KHỞI ĐỘNG THẤT BẠI] Tệp data/Phong.txt không hợp lệ hoặc trùng mã!\n" << UI::RESET;
        UI::pauseScreen();
        return false;
    }

    if (!DataValidator::validateFileNguoiThue("data/NguoiThue.txt", dsMaKH)) {
        cerr << UI::RED << "[KHỞI ĐỘNG THẤT BẠI] Tệp data/NguoiThue.txt không hợp lệ hoặc sai định dạng!\n" << UI::RESET;
        UI::pauseScreen();
        return false;
    }

    if (!DataValidator::validateFileHopDong("data/HopDong.txt", dsMaPhong, dsMaKH)) {
        cerr << UI::RED << "[KHOI DONG THAT BAI] Tep data/HopDong.txt vi pham rang buoc toan ven!\n" << UI::RESET;
        UI::pauseScreen();
        return false;
    }

    if (!DataValidator::validateFileHoaDon("data/HoaDon.txt", dsMaPhong)) {
        cerr << UI::RED << "[KHOI DONG THAT BAI] Tep data/HoaDon.txt co du lieu bat thuong/sai dinh dang!\n" << UI::RESET;
        UI::pauseScreen();
        return false;
    }

    cout << UI::GREEN << UI::BOLD << "[KIEM TRA THANH CONG] Toan bo du lieu he thong hop le.\n" << UI::RESET;
    UI::pauseScreen();
    return true;
}

// ============================================================================
// 1. BLOCK QUẢN LÝ PHÒNG
// ============================================================================
void menuQuanLyPhong(QuanLyPhong& qlp) {
    const string options[] = {
        "1. Hien thi danh sach phong",
        "2. Them phong moi",
        "3. Xoa phong",
        "4. Sap xep phong theo gia tang dan",
        "5. Dieu chinh bang gia he thong",
        "6. Sua thong tin phong",
        "7. Loc phong theo tieu chi",
        "0. Quay lai Menu chinh"
    };
    int n = 8;

    while (true) {
        int choice = UI::chonMenu("QUAN LY PHONG TRO", options, n);

        switch (choice) {
            case 0: // 1. Hien thi danh sach phong
                UI::inTieuDe("DANH SACH PHONG TRO");
                qlp.hienThiDanhSach();
                UI::pauseScreen();
                break;
            case 1: // 2. Them phong moi
                UI::inTieuDe("THEM PHONG TRO MOI");
                qlp.themPhong();
                UI::pauseScreen();
                break;
            case 2: { // 3. Xoa phong
                UI::inTieuDe("XOA PHONG TRO");
                string ma;
                cout << UI::YELLOW << "Nhap ma phong can xoa: " << UI::RESET;
                cin >> ma;
                cin.ignore();
                qlp.xoaPhong(ma);
                UI::pauseScreen();
                break;
            }
            case 3: // 4. Sap xep phong
                UI::inTieuDe("SAP XEP PHONG THEO GIA");
                qlp.sapXepTheoGia(true);
                cout << UI::GREEN << "[THONG BAO] Da sap xep danh sach theo gia tang dan!\n\n" << UI::RESET;
                qlp.hienThiDanhSach();
                UI::pauseScreen();
                break;
            case 4: // 5. Dieu chinh bang gia
                UI::inTieuDe("DIEU CHINH BANG GIA CO BAN");
                qlp.capNhatBangGia();
                UI::pauseScreen();
                break;
            case 5: // 6. Sua phong
                UI::inTieuDe("SUA THONG TIN PHONG");
                qlp.menuSuaPhong();
                UI::pauseScreen();
                break;
            case 6:
                UI::inTieuDe("LOC PHONG THEO TIEU CHI");
                qlp.menuLocPhong();
                UI::pauseScreen();
                break;
            case 7: // 0. Quay lai
                return;
        }
    }
}

// ============================================================================
// 2. BLOCK QUẢN LÝ HỢP ĐỒNG & KHÁCH THUÊ
// ============================================================================
void menuQuanLyHopDong(QuanLyKhachThue& qlkt, QuanLyHoaDon& qlhd) {
    const string options[] = {
        "1. Tao hop dong moi",
        "2. Tra phong (Ket thuc hop dong)",
        "3. Gia han hop dong",
        "4. Tra cuu khach thue",
        "5. Tra cuu hop dong theo ma phong",
        "6. Hien thi danh sach khach thue",
        "7. Hien thi danh sach hop dong",
        "0. Quay lai Menu chinh"
    };
    int n = 8;

    while (true) {
        int choice = UI::chonMenu("QUAN LY HOP DONG & KHACH THUE", options, n);

        switch (choice) {
            case 0: // 1. Tao hop dong moi
                UI::inTieuDe("TAO HOP DONG THUE MOI");
                qlkt.taoHopDongMoi();
                UI::pauseScreen();
                break;
            // Trong hàm menuQuanLyHopDong(QuanLyKhachThue& qlkt, QuanLyHoaDon& qlhd):
            case 1: { // 2. Tra phong (Ket thuc hop dong)
                UI::inTieuDe("KET THUC HOP DONG - TRA PHONG");
                string maPhong;
                cout << UI::YELLOW << "Nhap ma phong can tra: " << UI::RESET;
                cin >> maPhong;
                cin.ignore(10000, '\n');
                
                qlkt.ketThucHopDong(maPhong, qlhd); // Truyền thêm qlhd vào đây
                UI::pauseScreen();
                break;
            }
            case 2: { // 3. Gia han
                UI::inTieuDe("GIA HAN HOP DONG");
                string maHD, ngayMoi;
                cout << UI::YELLOW << "Nhap ma hop dong can gia han: " << UI::RESET;
                cin >> maHD;
                cout << UI::YELLOW << "Nhap ngay het han moi (dd/mm/yyyy): " << UI::RESET;
                cin >> ngayMoi;
                cin.ignore();
                qlkt.giaHanHopDong(maHD, ngayMoi);
                UI::pauseScreen();
                break;
            }
            case 3: { // 4. Tra cuu khach
                UI::inTieuDe("TRA CUU THONG TIN KHACH THUE");
                string tuKhoa;
                cout << UI::YELLOW << "Nhap CCCD / Ma KH / SDT can tim: " << UI::RESET;
                cin >> tuKhoa;
                cin.ignore();
                qlkt.traCuuKhachThue(tuKhoa);
                UI::pauseScreen();
                break;
            }
            case 4: { // 5. Tra cuu hop dong
                UI::inTieuDe("TRA CUU HOP DONG THEO PHONG");
                string maPhong;
                cout << UI::YELLOW << "Nhap ma phong can tim hop dong: " << UI::RESET;
                cin >> maPhong;
                cin.ignore();
                qlkt.traCuuHopDongTheoPhong(maPhong);
                UI::pauseScreen();
                break;
            }
            case 5: // Hien thi danh sach khach thue
                UI::inTieuDe("DANH SACH KHACH THUE");
                qlkt.hienThiDanhSachKhach();
                UI::pauseScreen();
                break;
            case 6:
                UI::inTieuDe("DANH SACH HOP DONG");
                qlkt.hienThiDanhSachHD();
                UI::pauseScreen();
                break;
            case 7: // 0. Quay lai
                return;
        }
    }
}

// ============================================================================
// 3. BLOCK QUẢN LÝ HÓA ĐƠN
// ============================================================================
void menuQuanLyHoaDon(QuanLyKhachThue& qlkt, QuanLyHoaDon& qlhd) {
    const string options[] = {
        "1. Tao hoa don moi",
        "2. In chi tiet hoa don",
        "3. Cap nhat thanh toan hoa don",
        "4. Hien thi danh sach hoa don",
        "5. Kiem tra tao lap va thanh toan hoa don theo thang",
        "0. Quay lai Menu chinh"
    };
    int n = 6;

    while (true) {
        int choice = UI::chonMenu("QUAN LY HOA DON DICH VU", options, n);

        switch (choice) {
            case 0: // 1. Tao hoa don
                UI::inTieuDe("TAO HOA DON MOI");
                qlhd.taoHoaDonMoi();
                UI::pauseScreen();
                break;
            case 1: { // 2. In chi tiet
                UI::inTieuDe("CHI TIET HOA DON");
                string maHoaDon;
                cout << UI::YELLOW << "Nhap ma hoa don can in: " << UI::RESET;
                cin >> maHoaDon;
                cin.ignore();
                qlhd.inChiTietHoaDon(maHoaDon);
                UI::pauseScreen();
                break;
            }
            case 2: { // 3. Cap nhat thanh toan
                UI::inTieuDe("CAP NHAT THANH TOAN");
                string maHoaDon;
                cout << UI::YELLOW << "Nhap ma hoa don khach da dong tien: " << UI::RESET;
                cin >> maHoaDon;
                cin.ignore();
                qlhd.capNhatThanhToan(maHoaDon);
                UI::pauseScreen();
                break;
            }
            case 3:
                UI::inTieuDe("DANH SACH HOA DON");
                qlhd.hienThiDanhSachHDo();
                UI::pauseScreen();
                break;
            case 4: {
                string thangNam;
                do
                {
                    cout << "Nhap thang/nam can kiem tra (mm/yyyy): ";
                    getline(cin, thangNam);
                    thangNam = trimString(thangNam);
                    if (!isValidMonthYearFormat(thangNam))
                    {
                        cout << UI::RED << "[LOI] Dinh dang sai! Vui long nhap dung mm/yyyy (VD: 12/2026).\n"
                             << UI::RESET;
                    }
                } while (!isValidMonthYearFormat(thangNam));

                qlkt.lietKeKhachChuaCoHoaDon(thangNam, qlhd);
                cout << "\nNhan Enter de tiep tuc...";
                cin.get();
                break;
            }

            case 5: // 0. Quay lai
                return;
        }
    }
}

// ============================================================================
// 4. BLOCK BÁO CÁO & THỐNG KÊ
// ============================================================================
void menuBaoCaoThongKe(QuanLyPhong& qlp, QuanLyHoaDon& qlhd) {
    const string options[] = {
        "1. Thong ke ty le lap day phong",
        "2. Thong ke doanh thu theo thang/nam",
        "0. Quay lai Menu chinh"
    };
    int n = 3;

    while (true) {
        int choice = UI::chonMenu("BAO CAO & THONG KE", options, n);

        switch (choice) {
            case 0: // 1. Ty le lap day
                UI::inTieuDe("THONG KE TY LE LAP DAY PHONG");
                qlp.thongKePhong();
                UI::pauseScreen();
                break;
            case 1: { // 2. Doanh thu
                UI::inTieuDe("THONG KE DOANH THU");
                string thangNam;
                cout << UI::YELLOW << "Nhap thang/nam can thong ke (MM/YYYY): " << UI::RESET;
                cin >> thangNam;
                cin.ignore();
                qlhd.thongKeDoanhThu(thangNam);
                UI::pauseScreen();
                break;
            }
            case 2: // 0. Quay lai
                return;
        }
    }
}

// ============================================================================
// MENU CHÍNH HỆ THỐNG
// ============================================================================
int main() {
    UI::setupConsole();

    if (!kiemTraDuLieuDauVao()) {
        cerr << UI::RED << "Chuong trinh dung lai de bao ve du lieu goc. Vui long kiem tra lai cac tep data/*.txt!\n" << UI::RESET;
        return 1;
    }

    QuanLyPhong qlp("data/Phong.txt");
    QuanLyKhachThue qlkt(qlp);
    QuanLyHoaDon qlhd(qlp);

    const string menuChinh[] = {
        "1. Quan ly Phong tro",
        "2. Quan ly Hop dong & Khach thue",
        "3. Quan ly Hoa don dich vu",
        "4. Bao cao & Thong ke",
        "0. Thoat chuong trinh"
    };
    int n = 5;

    while (true) {
        int choice = UI::chonMenu("HE THONG QUAN LY NHA TRO", menuChinh, n);

        switch (choice) {
            case 0:
                menuQuanLyPhong(qlp);
                break;
            case 1:
                menuQuanLyHopDong(qlkt, qlhd);
                break;
            case 2:
                menuQuanLyHoaDon(qlkt, qlhd);
                break;
            case 3:
                menuBaoCaoThongKe(qlp, qlhd);
                break;
            case 4: // Thoát
                UI::clearScreen();
                cout << UI::GREEN << UI::BOLD << "======================================================================\n";
                cout << "     [ĐANG THOÁT] Đã lưu toàn bộ dữ liệu an toàn vào các tệp tin.     \n";
                cout << "                          Tạm biệt và hẹn gặp lại!                     \n";
                cout << "======================================================================\n\n" << UI::RESET;
                return 0;
        }
    }

    return 0;
}