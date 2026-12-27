#include <wx/wx.h>
#include <wx/listctrl.h>
#include <wx/valnum.h>
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <sstream>

using namespace std;

// ============================================================================
// 1. CẤU TRÚC DỮ LIỆU TỰ VIẾT (DOUBLY LINKED LIST TEMPLATE)
// ============================================================================
template <typename T>
class Node {
public:
    T data;
    Node* next;
    Node* prev;
    Node(T val) : data(val), next(nullptr), prev(nullptr) {}
};

template <typename T>
class DoublyLinkedList {
private:
    Node<T>* head;
    Node<T>* tail;

    using CompareFunc = bool (*)(const T&, const T&);

    static bool defaultCompare(const T& a, const T& b) {
        return a < b;
    }

    Node<T>* split(Node<T>* node) {
        Node<T>* fast = node;
        Node<T>* slow = node;
        while (fast != nullptr && fast->next != nullptr && fast->next->next != nullptr) {
            fast = fast->next->next;
            slow = slow->next;
        }
        Node<T>* temp = slow->next;
        slow->next = nullptr;
        if (temp != nullptr) {
            temp->prev = nullptr;
        }
        return temp;
    }

    Node<T>* merge(Node<T>* first, Node<T>* second, CompareFunc cmp) {
        if (first == nullptr) return second;
        if (second == nullptr) return first;

        if (cmp(first->data, second->data)) {
            first->next = merge(first->next, second, cmp);
            if (first->next != nullptr) first->next->prev = first;
            first->prev = nullptr;
            return first;
        } else {
            second->next = merge(first, second->next, cmp);
            if (second->next != nullptr) second->next->prev = second;
            second->prev = nullptr;
            return second;
        }
    }

    Node<T>* mergeSort(Node<T>* node, CompareFunc cmp) {
        if (node == nullptr || node->next == nullptr) return node;
        Node<T>* second = split(node);
        node = mergeSort(node, cmp);
        second = mergeSort(second, cmp);
        return merge(node, second, cmp);
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}

    ~DoublyLinkedList() {
        clear();
    }

    void clear() {
        Node<T>* current = head;
        while (current != nullptr) {
            Node<T>* nextNode = current->next;
            delete current;
            current = nextNode;
        }
        head = tail = nullptr;
    }

    Node<T>* getHead() const { return head; }

    bool push_back(T val) {
        Node<T>* newNode = new (nothrow) Node<T>(val);
        if (newNode == nullptr) return false;

        if (head == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        return true;
    }

    bool remove(Node<T>* pos) {
        if (head == nullptr || pos == nullptr) return false;
        if (pos->prev != nullptr) pos->prev->next = pos->next;
        if (pos->next != nullptr) pos->next->prev = pos->prev;
        if (pos == head) head = pos->next;
        if (pos == tail) tail = pos->prev;
        delete pos;
        return true;
    }

    void sort(CompareFunc cmp = defaultCompare) {
        head = mergeSort(head, cmp);
        tail = head;
        if (tail != nullptr) {
            while (tail->next != nullptr) {
                tail = tail->next;
            }
        }
    }
};

// ============================================================================
// 2. MÔ HÌNH HƯỚNG ĐỐI TƯỢNG (OOP - PHONG, PHONGCHUAN, PHONGVIP)
// ============================================================================
class Phong {
protected:
    string maPhong;
    double dienTich;
    bool trangThai; // false: Trong, true: Da thue

    static double giaCoBan;

public:
    Phong(string ma = "", double dt = 0.0, bool tt = false)
        : maPhong(ma), dienTich(dt), trangThai(tt) {}

    virtual ~Phong() {}

    static double getGiaCoBan() { return giaCoBan; }
    static void setGiaCoBan(double gia) { giaCoBan = gia; }

    string getMaPhong() const { return maPhong; }
    double getDienTich() const { return dienTich; }
    bool getTrangThai() const { return trangThai; }

    void setDienTich(double dt) { dienTich = dt; }
    void setTrangThai(bool tt) { trangThai = tt; }

    virtual string getLoaiPhong() const = 0;
    virtual double tinhTienPhong() const = 0;
    virtual string toFileString() const = 0;
};

double Phong::giaCoBan = 1500000;

class PhongChuan : public Phong {
public:
    PhongChuan(string ma = "", double dt = 0.0, bool tt = false)
        : Phong(ma, dt, tt) {}

    string getLoaiPhong() const override { return "CHUAN"; }
    double tinhTienPhong() const override { return giaCoBan; }

    string toFileString() const override {
        stringstream ss;
        ss << "CHUAN|" << maPhong << "|" << fixed << setprecision(2) << dienTich << "|" << (trangThai ? 1 : 0);
        return ss.str();
    }
};

class PhongVIP : public Phong {
private:
    static double phiDichVuVIP;

public:
    PhongVIP(string ma = "", double dt = 0.0, bool tt = false)
        : Phong(ma, dt, tt) {}

    static double getPhiDichVuVIP() { return phiDichVuVIP; }
    static void setPhiDichVuVIP(double phi) { phiDichVuVIP = phi; }

    string getLoaiPhong() const override { return "VIP"; }
    double tinhTienPhong() const override { return giaCoBan + phiDichVuVIP; }

    string toFileString() const override {
        stringstream ss;
        ss << "VIP|" << maPhong << "|" << fixed << setprecision(2) << dienTich << "|" << (trangThai ? 1 : 0);
        return ss.str();
    }
};

double PhongVIP::phiDichVuVIP = 500000;

// ============================================================================
// 3. TẦNG NGHIỆP VỤ & LƯU TRỮ (QUANLYPHONG)
// ============================================================================
class QuanLyPhong {
private:
    DoublyLinkedList<Phong*> danhSachPhong;
    string filePhong;
    string fileCauHinh;

public:
    QuanLyPhong(string fPhong = "Phong.txt", string fConfig = "CauHinh.txt")
        : filePhong(fPhong), fileCauHinh(fConfig) {
        docCauHinh();
        docFilePhong();
    }

    ~QuanLyPhong() {
        ghiFilePhong();
        ghiCauHinh();
        giaiPhongBoNho();
    }

    void giaiPhongBoNho() {
        Node<Phong*>* cur = danhSachPhong.getHead();
        while (cur != nullptr) {
            delete cur->data;
            cur = cur->next;
        }
        danhSachPhong.clear();
    }

    DoublyLinkedList<Phong*>& getDanhSachPhong() { return danhSachPhong; }

    void docCauHinh() {
        ifstream fin(fileCauHinh);
        if (fin.is_open()) {
            double giaCB, phiVIP;
            if (fin >> giaCB >> phiVIP) {
                Phong::setGiaCoBan(giaCB);
                PhongVIP::setPhiDichVuVIP(phiVIP);
            }
            fin.close();
        }
    }

    void ghiCauHinh() {
        ofstream fout(fileCauHinh);
        if (fout.is_open()) {
            fout << fixed << setprecision(0) << Phong::getGiaCoBan() << " " << PhongVIP::getPhiDichVuVIP() << "\n";
            fout.close();
        }
    }

    void docFilePhong() {
        ifstream fin(filePhong);
        if (!fin.is_open()) return;

        string line;
        while (getline(fin, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string loai, ma, dtStr, ttStr;

            getline(ss, loai, '|');
            getline(ss, ma, '|');
            getline(ss, dtStr, '|');
            getline(ss, ttStr, '|');

            double dt = stod(dtStr);
            bool tt = (ttStr == "1");

            if (loai == "CHUAN") {
                danhSachPhong.push_back(new PhongChuan(ma, dt, tt));
            } else if (loai == "VIP") {
                danhSachPhong.push_back(new PhongVIP(ma, dt, tt));
            }
        }
        fin.close();
    }

    void ghiFilePhong() {
        ofstream fout(filePhong);
        if (!fout.is_open()) return;

        Node<Phong*>* cur = danhSachPhong.getHead();
        while (cur != nullptr) {
            fout << cur->data->toFileString() << "\n";
            cur = cur->next;
        }
        fout.close();
    }

    Phong* timTheoMa(const string& ma) {
        Node<Phong*>* cur = danhSachPhong.getHead();
        while (cur != nullptr) {
            if (cur->data->getMaPhong() == ma) return cur->data;
            cur = cur->next;
        }
        return nullptr;
    }

    bool themPhong(Phong* p) {
        if (p == nullptr || timTheoMa(p->getMaPhong()) != nullptr) return false;
        danhSachPhong.push_back(p);
        ghiFilePhong();
        return true;
    }

    bool xoaPhong(const string& ma, string& errorMsg) {
        Node<Phong*>* cur = danhSachPhong.getHead();
        while (cur != nullptr) {
            if (cur->data->getMaPhong() == ma) {
                if (cur->data->getTrangThai()) {
                    errorMsg = "Khong the xoa phong dang co nguoi thue!";
                    return false;
                }
                delete cur->data;
                danhSachPhong.remove(cur);
                ghiFilePhong();
                return true;
            }
            cur = cur->next;
        }
        errorMsg = "Khong tim thay ma phong!";
        return false;
    }

    void sapXepTheoGia(bool tangDan = true) {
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
};

// ============================================================================
// 4. GIAO DIỆN ĐỒ HỌA VỚI WXWIDGETS (GUI)
// ============================================================================
class MainFrame : public wxFrame {
private:
    QuanLyPhong qlp;

    wxListCtrl* listCtrl;
    wxTextCtrl* txtMaPhong;
    wxTextCtrl* txtDienTich;
    wxChoice* choiceLoaiPhong;

    void KhoiTaoGiaoDien() {
        wxPanel* panel = new wxPanel(this, wxID_ANY);
        wxBoxSizer* mainSizer = new wxBoxSizer(wxVERTICAL);

        // Header Title
        wxStaticText* title = new wxStaticText(panel, wxID_ANY, wxT("HỆ THỐNG QUẢN LÝ PHÒNG TRỌ (PBL 2)"));
        title->SetFont(wxFont(14, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        mainSizer->Add(title, 0, wxALIGN_CENTER | wxALL, 10);

        // Bang danh sach phong (wxListCtrl)
        listCtrl = new wxListCtrl(panel, wxID_ANY, wxDefaultPosition, wxSize(650, 250), wxLC_REPORT | wxLC_SINGLE_SEL);
        listCtrl->InsertColumn(0, wxT("Mã phòng"), wxLIST_FORMAT_LEFT, 120);
        listCtrl->InsertColumn(1, wxT("Loại phòng"), wxLIST_FORMAT_CENTER, 120);
        listCtrl->InsertColumn(2, wxT("Diện tích (m²)"), wxLIST_FORMAT_RIGHT, 120);
        listCtrl->InsertColumn(3, wxT("Giá thuê (VND)"), wxLIST_FORMAT_RIGHT, 140);
        listCtrl->InsertColumn(4, wxT("Trạng thái"), wxLIST_FORMAT_CENTER, 130);
        mainSizer->Add(listCtrl, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);

        // Form nhap lieu
        wxStaticBoxSizer* inputGroup = new wxStaticBoxSizer(wxHORIZONTAL, panel, wxT("Thêm phòng mới"));
        
        inputGroup->Add(new wxStaticText(panel, wxID_ANY, wxT("Mã phòng:")), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 5);
        txtMaPhong = new wxTextCtrl(panel, wxID_ANY, "", wxDefaultPosition, wxSize(80, -1));
        inputGroup->Add(txtMaPhong, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 15);

        inputGroup->Add(new wxStaticText(panel, wxID_ANY, wxT("Loại:")), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 5);
        wxArrayString loaiChoices;
        loaiChoices.Add(wxT("Chuẩn"));
        loaiChoices.Add(wxT("VIP"));
        choiceLoaiPhong = new wxChoice(panel, wxID_ANY, wxDefaultPosition, wxSize(90, -1), loaiChoices);
        choiceLoaiPhong->SetSelection(0);
        inputGroup->Add(choiceLoaiPhong, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 15);

        inputGroup->Add(new wxStaticText(panel, wxID_ANY, wxT("Diện tích (m²):")), 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 5);
        txtDienTich = new wxTextCtrl(panel, wxID_ANY, "", wxDefaultPosition, wxSize(80, -1));
        inputGroup->Add(txtDienTich, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 15);

        wxButton* btnThem = new wxButton(panel, wxID_ANY, wxT("Thêm Phòng"));
        btnThem->Bind(wxEVT_BUTTON, &MainFrame::OnThemPhong, this);
        inputGroup->Add(btnThem, 0, wxALIGN_CENTER_VERTICAL, 0);

        mainSizer->Add(inputGroup, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 10);

        // Thanh cong cu chuc nang
        wxBoxSizer* btnSizer = new wxBoxSizer(wxHORIZONTAL);

        wxButton* btnXoa = new wxButton(panel, wxID_ANY, wxT("Xóa Phòng Chọn"));
        btnXoa->Bind(wxEVT_BUTTON, &MainFrame::OnXoaPhong, this);
        btnSizer->Add(btnXoa, 0, wxRIGHT, 10);

        wxButton* btnSapXep = new wxButton(panel, wxID_ANY, wxT("Sắp Xếp Giá Tăng Dần"));
        btnSapXep->Bind(wxEVT_BUTTON, &MainFrame::OnSapXep, this);
        btnSizer->Add(btnSapXep, 0, wxRIGHT, 10);

        wxButton* btnBangGia = new wxButton(panel, wxID_ANY, wxT("Cập Nhật Bảng Giá"));
        btnBangGia->Bind(wxEVT_BUTTON, &MainFrame::OnCapNhatGia, this);
        btnSizer->Add(btnBangGia, 0, wxRIGHT, 10);

        wxButton* btnThongKe = new wxButton(panel, wxID_ANY, wxT("Thống Kê"));
        btnThongKe->Bind(wxEVT_BUTTON, &MainFrame::OnThongKe, this);
        btnSizer->Add(btnThongKe, 0, 0);

        mainSizer->Add(btnSizer, 0, wxALIGN_CENTER | wxBOTTOM, 15);

        panel->SetSizer(mainSizer);
        LoadDataToList();
    }

    void LoadDataToList() {
        listCtrl->DeleteAllItems();
        Node<Phong*>* cur = qlp.getDanhSachPhong().getHead();
        int index = 0;

        while (cur != nullptr) {
            Phong* p = cur->data;
            long itemIdx = listCtrl->InsertItem(index, wxString::FromUTF8(p->getMaPhong().c_str()));
            listCtrl->SetItem(itemIdx, 1, wxString::FromUTF8(p->getLoaiPhong().c_str()));
            
            stringstream ssDT, ssGia;
            ssDT << fixed << setprecision(1) << p->getDienTich();
            ssGia << fixed << setprecision(0) << p->tinhTienPhong();

            listCtrl->SetItem(itemIdx, 2, wxString::FromUTF8(ssDT.str().c_str()));
            listCtrl->SetItem(itemIdx, 3, wxString::FromUTF8(ssGia.str().c_str()));
            listCtrl->SetItem(itemIdx, 4, p->getTrangThai() ? wxT("Đã thuê") : wxT("Còn trống"));

            cur = cur->next;
            index++;
        }
    }

    void OnThemPhong(wxCommandEvent& event) {
        string ma = string(txtMaPhong->GetValue().mb_str());
        string dtStr = string(txtDienTich->GetValue().mb_str());

        if (ma.empty() || dtStr.empty()) {
            wxMessageBox(wxT("Vui lòng nhập đầy đủ Mã phòng và Diện tích!"), wxT("Cảnh báo"), wxOK | wxICON_WARNING);
            return;
        }

        double dt = 0.0;
        try {
            dt = stod(dtStr);
        } catch (...) {
            wxMessageBox(wxT("Diện tích phải là số hợp lệ!"), wxT("Lỗi"), wxOK | wxICON_ERROR);
            return;
        }

        int loaiSel = choiceLoaiPhong->GetSelection();
        Phong* p = nullptr;
        if (loaiSel == 0) {
            p = new PhongChuan(ma, dt, false);
        } else {
            p = new PhongVIP(ma, dt, false);
        }

        if (!qlp.themPhong(p)) {
            delete p;
            wxMessageBox(wxT("Mã phòng đã tồn tại trong hệ thống!"), wxT("Lỗi"), wxOK | wxICON_ERROR);
            return;
        }

        txtMaPhong->Clear();
        txtDienTich->Clear();
        LoadDataToList();
        wxMessageBox(wxT("Thêm phòng mới thành công!"), wxT("Thông báo"), wxOK | wxICON_INFORMATION);
    }

    void OnXoaPhong(wxCommandEvent& event) {
        long sel = listCtrl->GetNextItem(-1, wxLIST_NEXT_ALL, wxLIST_STATE_SELECTED);
        if (sel == -1) {
            wxMessageBox(wxT("Vui lòng chọn phòng cần xóa từ danh sách!"), wxT("Thông báo"), wxOK | wxICON_WARNING);
            return;
        }

        string ma = string(listCtrl->GetItemText(sel, 0).mb_str());
        string err;
        if (!qlp.xoaPhong(ma, err)) {
            wxMessageBox(wxString::FromUTF8(err.c_str()), wxT("Lỗi"), wxOK | wxICON_ERROR);
            return;
        }

        LoadDataToList();
        wxMessageBox(wxT("Đã xóa phòng thành công!"), wxT("Thông báo"), wxOK | wxICON_INFORMATION);
    }

    void OnSapXep(wxCommandEvent& event) {
        qlp.sapXepTheoGia(true);
        LoadDataToList();
    }

    void OnCapNhatGia(wxCommandEvent& event) {
        wxString giaCBStr = wxGetTextFromUser(wxT("Nhập giá cơ bản mới (VND):"), wxT("Cập nhật bảng giá"), 
                                              wxString::Format(wxT("%.0f"), Phong::getGiaCoBan()));
        if (giaCBStr.empty()) return;

        wxString phiVIPStr = wxGetTextFromUser(wxT("Nhập phụ phí VIP mới (VND):"), wxT("Cập nhật bảng giá"), 
                                               wxString::Format(wxT("%.0f"), PhongVIP::getPhiDichVuVIP()));
        if (phiVIPStr.empty()) return;

        try {
            double giaCB = stod(string(giaCBStr.mb_str()));
            double phiVIP = stod(string(phiVIPStr.mb_str()));
            Phong::setGiaCoBan(giaCB);
            PhongVIP::setPhiDichVuVIP(phiVIP);
            qlp.ghiCauHinh();
            LoadDataToList();
            wxMessageBox(wxT("Đã cập nhật bảng giá toàn bộ hệ thống!"), wxT("Thành công"), wxOK | wxICON_INFORMATION);
        } catch (...) {
            wxMessageBox(wxT("Số tiền nhập vào không hợp lệ!"), wxT("Lỗi"), wxOK | wxICON_ERROR);
        }
    }

    void OnThongKe(wxCommandEvent& event) {
        int tong = 0, daThue = 0;
        Node<Phong*>* cur = qlp.getDanhSachPhong().getHead();
        while (cur != nullptr) {
            tong++;
            if (cur->data->getTrangThai()) daThue++;
            cur = cur->next;
        }

        double tyLe = (tong > 0) ? (((double)daThue / tong) * 100.0) : 0.0;
        wxString msg = wxString::Format(
            wxT("Tổng số phòng: %d\nSố phòng đã thuê: %d\nSố phòng còn trống: %d\n\nTỷ lệ lấp đầy: %.2f%%"),
            tong, daThue, (tong - daThue), tyLe
        );

        wxMessageBox(msg, wxT("Báo cáo thống kê"), wxOK | wxICON_INFORMATION);
    }

public:
    MainFrame() : wxFrame(nullptr, wxID_ANY, wxT("PBL 2 - Quản Lý Nhà Trọ"), wxDefaultPosition, wxSize(700, 480)) {
        KhoiTaoGiaoDien();
        Center();
    }
};

class MyApp : public wxApp {
public:
    virtual bool OnInit() {
        MainFrame* frame = new MainFrame();
        frame->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(MyApp);