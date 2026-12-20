
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// Lop co so ThiSinh
class ThiSinh {
protected:
    string maThiSinh;
    string tenThiSinh;
    double tongDiem;
    int xepHang;

public:
    ThiSinh(string ma = "", string ten = "") {
        maThiSinh = ma;
        tenThiSinh = ten;
        tongDiem = 0;
        xepHang = 0;
    }

    virtual ~ThiSinh() {}

    virtual void nhap() {
        cout << "Nhap ma thi sinh: ";
        cin >> maThiSinh;

        cout << "Nhap ten thi sinh: ";
        cin.ignore();
        getline(cin, tenThiSinh);
    }

    virtual void xuat() const {
        cout << "Ma thi sinh: " << maThiSinh << endl;
        cout << "Ten thi sinh: " << tenThiSinh << endl;
        cout << "Tong diem: " << tongDiem << endl;
        cout << "Xep hang: " << xepHang << endl;
    }

    void setTongDiem(double diem) {
        tongDiem = diem;
    }

    double getTongDiem() const {
        return tongDiem;
    }

    void setXepHang(int hang) {
        xepHang = hang;
    }

    // Toan tu so sanh diem
    bool operator>(const ThiSinh& other) const {
        return tongDiem > other.tongDiem;
    }

    bool operator==(const ThiSinh& other) const {
        return tongDiem == other.tongDiem;
    }
};

// Lop thi sinh ca nhan
class ThiSinhCaNhan : public ThiSinh {
private:
    string ngaySinh;
    string truong;

public:
    ThiSinhCaNhan() : ThiSinh() {}

    void nhap() override {
        ThiSinh::nhap();

        cout << "Nhap ngay sinh: ";
        getline(cin, ngaySinh);

        cout << "Nhap truong: ";
        getline(cin, truong);
    }

    void xuat() const override {
        cout << "\n--- THI SINH CA NHAN ---\n";
        ThiSinh::xuat();
        cout << "Ngay sinh: " << ngaySinh << endl;
        cout << "Truong: " << truong << endl;
    }
};

// Lop thi sinh doi
class ThiSinhDoi : public ThiSinh {
private:
    vector<string> thanhVien;
    int soLuong;

public:
    ThiSinhDoi() : ThiSinh(), soLuong(0) {}

    void nhap() override {
        ThiSinh::nhap();

        cout << "Nhap so luong thanh vien: ";
        cin >> soLuong;
        cin.ignore();

        thanhVien.clear();

        for (int i = 0; i < soLuong; i++) {
            string ten;
            cout << "Nhap ten thanh vien " << i + 1 << ": ";
            getline(cin, ten);
            thanhVien.push_back(ten);
        }
    }

    void xuat() const override {
        cout << "\n--- THI SINH DOI ---\n";
        ThiSinh::xuat();

        cout << "So luong thanh vien: " << soLuong << endl;
        cout << "Danh sach thanh vien:\n";

        for (int i = 0; i < thanhVien.size(); i++) {
            cout << i + 1 << ". " << thanhVien[i] << endl;
        }
    }
};

