#ifndef PHONG_H
#define PHONG_H

#include<bits/stdc++.h>
using namespace std;

struct Criteria {
    string maPhong = "";         // "" nghĩa là bỏ qua, lọc tất cả
    string loaiPhong = "";       // "CHUAN", "VIP" hoặc ""
    double minDienTich = -1;     // -1 nghĩa là không giới hạn dưới
    double maxDienTich = -1;     // -1 nghĩa là không giới hạn trên
    double minGia = -1;          // -1 nghĩa là không giới hạn giá thấp nhất
    double maxGia = -1;          // -1 nghĩa là không giới hạn giá cao nhất
    int trangThai = -1;          // -1: Tất cả, 0: Trống, 1: Đã thuê
};

class Phong {
	protected:
		string maPhong;
		bool trangThai; // FALSE neu dang trong va TRUE neu nguoc lai
	
	public:
		Phong (string ma = "", double dt = 0.0, bool tt = false)
			: maPhong(ma), dienTich(dt), trangThai(tt) {}
		
		virtual ~Phong() {}

		static double getGiaCoBan() { return giaCoBan; }
    	static void setGiaCoBan(double gia) { giaCoBan = gia; }
		
		double dienTich;
		static double giaCoBan;
		string getMaPhong () const { return maPhong; }
		double getDienTich () const { return dienTich; }
		bool getTrangThai () const { return trangThai; }
		
		void setMaPhong (string maPhongMoi) { maPhong = maPhongMoi; }
		void setDienTich (double dienTichMoi) { dienTich = dienTichMoi; }
		void setTrangThai (bool trangThaiMoi) { trangThai = trangThaiMoi; }
		
		virtual string getLoaiPhong () const = 0;
		virtual double tinhTienPhong () const = 0;
		virtual void nhapThongTin () = 0;
		virtual void xuatThongTin () const = 0;
		virtual string toFileString () const = 0;
		
		bool operator==(const Phong& other) const {
	        return this->maPhong == other.maPhong;
	    }
	
	    bool operator<(const Phong& other) const {
	        return this->tinhTienPhong() < other.tinhTienPhong();
	    }

		static bool matchCriteria(const Phong* p, const Criteria& c) {
			if (p == nullptr) return false;

			if (!c.maPhong.empty() && p->getMaPhong() != c.maPhong) {
				return false;
			}

			if (!c.loaiPhong.empty() && p->getLoaiPhong() != c.loaiPhong) {
				return false;
			}

			if (c.minDienTich >= 0 && p->getDienTich() < c.minDienTich) {
				return false;
			}
			if (c.maxDienTich >= 0 && p->getDienTich() > c.maxDienTich) {
				return false;
			}

			double gia = p->tinhTienPhong();
			if (c.minGia >= 0 && gia < c.minGia) {
				return false;
			}
			if (c.maxGia >= 0 && gia > c.maxGia) {
				return false;
			}

			if (c.trangThai != -1 && p->getTrangThai() != (c.trangThai == 1)) {
				return false;
			}

			return true;
		}
};

class PhongChuan : public Phong {
	public:
		PhongChuan (string ma = "", double dt = 0.0, bool tt = false)
			: Phong (ma, dt, tt) {}
		
		string getLoaiPhong () const override {
			return "CHUAN";
		}
		
		double tinhTienPhong () const override {
			return giaCoBan;
		}
		
		void nhapThongTin () override {
			cout << "=== NHẬP THÔNG TIN CHO PHÒNG ===\n";
			cout << "Mã phòng: "; cin >> maPhong;
			cin.ignore();
			cout << "Diện tích phòng: "; cin >> dienTich;
			trangThai = false;
		}
		
		void xuatThongTin () const override {
			cout << left << setw(10) << maPhong 
             << setw(10) << "Chuẩn" 
             << setw(12) << fixed << setprecision(1) << dienTich 
             << setw(15) << fixed << setprecision(0) << tinhTienPhong() 
             << setw(12) << (trangThai == true ? "Đã thuê" : "Trống") << "\n";
		}
		
		string toFileString() const override {
	        stringstream ss;
	        ss << "CHUAN|" << maPhong << "|" 
	           << fixed << setprecision(2) << dienTich << "|" 
	           << (trangThai ? 1 : 0);
	        return ss.str();
	    }
};

class PhongVIP : public Phong {
	private:
		static double phiDichVuVIP;
	
	public:
		PhongVIP(string ma = "", double dt = 0.0, bool tt = false)
        : Phong(ma, dt, tt) {}
		
		string getLoaiPhong() const override {
			return "VIP";
		}
		
		static double getPhiDichVuVIP() { return phiDichVuVIP; }
    	static void setPhiDichVuVIP(double phi) { phiDichVuVIP = phi; }
		
		double tinhTienPhong() const override {
			return giaCoBan + phiDichVuVIP;
		}
		
		void nhapThongTin () override {
			cout << "=== NHẬP THÔNG TIN CHO PHÒNG ===\n";
			cout << "Mã phòng: "; cin >> maPhong;
			cin.ignore();
			cout << "Diện tích phòng (m^2): "; cin >> dienTich;
			trangThai = false;
		}
		
		void xuatThongTin () const override {
			cout << left << setw(10) << maPhong 
             << setw(10) << "VIP" 
             << setw(12) << fixed << setprecision(1) << dienTich 
             << setw(15) << fixed << setprecision(0) << tinhTienPhong() 
             << setw(12) << (trangThai == true ? "Đã thuê" : "Trống") << "\n";
		}
		
		string toFileString() const override {
	        stringstream ss;
			ss << fixed << setprecision(2);
			ss << "VIP|" 
				<< maPhong << "|" 
				<< dienTich << "|" 
				<< (trangThai ? "1" : "0");
			return ss.str();
	    }
};

#endif