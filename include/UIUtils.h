#ifndef UI_UTILS_H
#define UI_UTILS_H
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

#ifdef _WIN32
    #include <conio.h>
    #include <windows.h>
#else
    #include <termios.h>
    #include <unistd.h>
#endif

namespace UI {
    // 1. Định nghĩa các mã màu và định dạng ANSI
    const string RESET       = "\033[0m";
    const string BOLD        = "\033[1m";
    const string RED         = "\033[31m";
    const string GREEN       = "\033[32m";
    const string YELLOW      = "\033[33m";
    const string BLUE        = "\033[34m";
    const string MAGENTA     = "\033[35m";
    const string CYAN        = "\033[36m";
    const string WHITE       = "\033[37m";

    const string BG_BLUE     = "\033[44m";
    const string BG_CYAN     = "\033[46m";
    const string BG_DARK     = "\033[40m";

    // 2. Kích hoạt Virtual Terminal và mã hóa UTF-8 trên Windows
    inline void setupConsole() {
#ifdef _WIN32
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut != INVALID_HANDLE_VALUE) {
            DWORD dwMode = 0;
            if (GetConsoleMode(hOut, &dwMode)) {
                dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
                SetConsoleMode(hOut, dwMode);
            }
        }
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
#endif
    }

    // 3. Xóa sạch màn hình và đưa con trỏ về góc trên cùng bên trái
    // 3. Xóa sạch màn hình triệt để trên mọi terminal
    inline void clearScreen() {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
        std::cout << "\033[2J\033[1;1H" << std::flush;
#endif
    }

    // 4. Dừng màn hình chờ người dùng bấm phím bất kỳ
    inline void pauseScreen() {
    cout << "\n" << YELLOW << ">> Nhấn phím bất kỳ để tiếp tục..." << RESET;
#ifdef _WIN32
    // Xả sạch phím thừa trong buffer console nếu có
    while (_kbhit()) {
        _getch();
    }
    _getch(); // Đợi phím bấm thực sự từ người dùng
#else
    cin.clear();
    cin.ignore(10000, '\n');
    getchar();
#endif
}

    // 5. In thanh tiêu đề giao diện
    inline void inTieuDe(const string& tieuDe) {
        clearScreen();
        cout << CYAN << "======================================================================\n" << RESET;
        cout << BOLD << BG_BLUE << WHITE << "                   " << tieuDe << "                   " << RESET << "\n";
        cout << CYAN << "======================================================================\n\n" << RESET;
    }

    // 6. Menu điều hướng bằng phím mũi tên Lên/Xuống và Enter
    inline int chonMenu(const string& tieuDe, const string options[], int n) {
        int selected = 0;
        while (true) {
            inTieuDe(tieuDe);
            for (int i = 0; i < n; ++i) {
                if (i == selected) {
                    // Tùy chọn đang được trỏ tới: highlight xanh lá + mũi tên
                    cout << GREEN << BOLD << "  --> [ " << options[i] << " ]" << RESET << "\n";
                } else {
                    cout << "        " << options[i] << "\n";
                }
            }
            cout << "\n" << YELLOW << "(Dùng mũi tên Lên/Xuống để chọn, Enter để xác nhận)" << RESET << "\n";

#ifdef _WIN32
            int key = _getch();
            if (key == 0 || key == 224) { // Bắt phím điều hướng (mũi tên)
                key = _getch();
                if (key == 72) { // Mũi tên lên
                    selected = (selected - 1 + n) % n;
                } else if (key == 80) { // Mũi tên xuống
                    selected = (selected + 1) % n;
                }
            } else if (key == 13) { // Phím Enter
                return selected;
            }
#else
            // Hỗ trợ bắt phím mũi tên trên môi trường Linux/macOS
            struct termios oldt, newt;
            tcgetattr(STDIN_FILENO, &oldt);
            newt = oldt;
            newt.c_lflag &= ~(ICANON | ECHO);
            tcsetattr(STDIN_FILENO, TCSANOW, &newt);

            int c = getchar();
            if (c == 27) { // Ký tự Escape
                getchar(); // Bỏ qua '['
                int arrow = getchar();
                if (arrow == 'A') { // Mũi tên lên
                    selected = (selected - 1 + n) % n;
                } else if (arrow == 'B') { // Mũi tên xuống
                    selected = (selected + 1) % n;
                }
            } else if (c == 10) { // Phím Enter
                tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
                return selected;
            }
            tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
#endif
        }
    }

    inline bool kiemTraPhanCachHopLe(const std::string& line, char& kyTuSai) {
        if (line.empty()) return true;

        bool coDauGachDung = false;

        for (size_t i = 0; i < line.length(); ++i) {
            char c = line[i];

            // 1. Chặn dấu phẩy tuyệt đối (không có trường nào dùng dấu phẩy)
            if (c == ',') {
                kyTuSai = c;
                return false;
            }

            // 2. Xử lý dấu gạch chéo '/':
            // Chỉ hợp lệ khi nằm giữa 2 chữ số (ví dụ: 10/2026 trong tháng năm hoặc 15/08/2026)
            if (c == '/') {
                bool truocLaSo = (i > 0 && isdigit(static_cast<unsigned char>(line[i - 1])));
                bool sauLaSo   = (i + 1 < line.length() && isdigit(static_cast<unsigned char>(line[i + 1])));

                if (!truocLaSo || !sauLaSo) {
                    kyTuSai = c;
                    return false; // Dùng '/' làm dấu phân cách trường -> Báo lỗi
                }
            }

            // 3. Xử lý dấu chấm '.':
            // Chỉ hợp lệ khi là dấu thập phân (ví dụ: 25.5 m2)
            if (c == '.') {
                bool truocLaSo = (i > 0 && isdigit(static_cast<unsigned char>(line[i - 1])));
                bool sauLaSo   = (i + 1 < line.length() && isdigit(static_cast<unsigned char>(line[i + 1])));

                if (!truocLaSo || !sauLaSo) {
                    kyTuSai = c;
                    return false; // Dùng '.' làm dấu phân cách trường -> Báo lỗi
                }
            }

            // 4. Ghi nhận dấu phân cách chuẩn
            if (c == '|') {
                coDauGachDung = true;
            }
        }
        if (!coDauGachDung) {
                kyTuSai = '\0';
                return false;
            }

        return true;
    }

    inline int doiRaChiSoThang(const std::string& dateStr) {
        // Nếu là dd/mm/yyyy (độ dài 10: ví dụ 01/10/2026)
        if (dateStr.length() == 10) {
            int m = std::stoi(dateStr.substr(3, 2));
            int y = std::stoi(dateStr.substr(6, 4));
            return y * 12 + m;
        }
        // Nếu là mm/yyyy (độ dài 7: ví dụ 10/2026)
        if (dateStr.length() == 7) {
            int m = std::stoi(dateStr.substr(0, 2));
            int y = std::stoi(dateStr.substr(3, 4));
            return y * 12 + m;
        }
        return -1;
    }
    inline int parseDate(const std::string& dateStr) {
        if (dateStr.length() < 10) return 0;
        std::string d = dateStr.substr(0, 2);
        std::string m = dateStr.substr(3, 2);
        std::string y = dateStr.substr(6, 4);
        std::string result = y + m + d;
        int num = 0;
        for (size_t i = 0; i < result.length(); i++) {
            num = num * 10 + (result[i] - '0');
        }
        return num; 
    }
    inline int parseThangNam(const string &tn)
    {
        if (tn.length() < 7)
            return 0;
        int thang = stoi(tn.substr(0, 2));
        int nam = stoi(tn.substr(3, 4));
        return nam * 100 + thang;
    }
}

#endif // UI_UTILS_H