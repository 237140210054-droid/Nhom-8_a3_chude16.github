
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
using namespace std;

// Lop GiamKhao
class GiamKhao {
private:
    string ten;
    double diem;
    double trongSo;

public:
    GiamKhao(string ten, double diem, double trongSo = 1) {
        this->ten = ten;
        this->diem = diem;
        this->trongSo = trongSo;
    }

    string getTen() {
        return ten;
    }

    double getDiem() {
        return diem;
    }

    double getTrongSo() {
        return trongSo;
    }
};

// Lop truu tuong CachTinhDiem
class CachTinhDiem {
public:
    virtual double tinhDiem(vector<GiamKhao> ds) = 0;

    virtual string getTenCachTinh() = 0;

    virtual ~CachTinhDiem() {}
};

// Cach 1: Tinh tong diem
class TongDiem : public CachTinhDiem {
public:
    double tinhDiem(vector<GiamKhao> ds) override {
        double tong = 0;

        for (int i = 0; i < ds.size(); i++) {
            tong += ds[i].getDiem();
        }

        return tong;
    }

    string getTenCachTinh() override {
        return "Tong diem";
    }
};

// Cach 2: Bo diem cao nhat va thap nhat
class BoCaoThap : public CachTinhDiem {
public:
    double tinhDiem(vector<GiamKhao> ds) override {
        if (ds.size() < 3) {
            cout << "Can it nhat 3 giam khao!\n";
            return 0;
        }

        double tong = 0;
        double caoNhat = ds[0].getDiem();
        double thapNhat = ds[0].getDiem();

        for (int i = 0; i < ds.size(); i++) {
            double diem = ds[i].getDiem();

            tong += diem;

            if (diem > caoNhat)
                caoNhat = diem;

            if (diem < thapNhat)
                thapNhat = diem;
        }

        return tong - caoNhat - thapNhat;
    }

    string getTenCachTinh() override {
        return "Bo diem cao nhat va thap nhat";
    }
};

// Cach 3: Tinh trung binh co trong so
class TrungBinhTrongSo : public CachTinhDiem {
public:
    double tinhDiem(vector<GiamKhao> ds) override {
        double tongDiem = 0;
        double tongTrongSo = 0;

        for (int i = 0; i < ds.size(); i++) {
            tongDiem += ds[i].getDiem()
                        * ds[i].getTrongSo();

            tongTrongSo += ds[i].getTrongSo();
        }

        if (tongTrongSo == 0)
            return 0;

        return tongDiem / tongTrongSo;
    }

    string getTenCachTinh() override {
        return "Trung binh co trong so";
    }
};

// Ham main
int main() {
    vector<GiamKhao> ds;

    ds.push_back(GiamKhao("Giam khao 1", 8.0, 1));
    ds.push_back(GiamKhao("Giam khao 2", 9.0, 2));
    ds.push_back(GiamKhao("Giam khao 3", 7.0, 1));
    ds.push_back(GiamKhao("Giam khao 4", 10.0, 3));
    ds.push_back(GiamKhao("Giam khao 5", 6.0, 1));

    cout << "===== DANH SACH GIAM KHAO =====\n";

    for (int i = 0; i < ds.size(); i++) {
        cout << ds[i].getTen()
             << " - Diem: " << ds[i].getDiem()
             << " - Trong so: " << ds[i].getTrongSo()
             << endl;
    }

    // Tao cac doi tuong tinh diem
    TongDiem tong;
    BoCaoThap bo;
    TrungBinhTrongSo tb;

    // Su dung da hinh
    CachTinhDiem* cachTinh[3];

    cachTinh[0] = &tong;
    cachTinh[1] = &bo;
    cachTinh[2] = &tb;

    cout << "\n===== KET QUA TINH DIEM =====\n";

    for (int i = 0; i < 3; i++) {
        cout << cachTinh[i]->getTenCachTinh()
             << ": "
             << fixed << setprecision(2)
             << cachTinh[i]->tinhDiem(ds)
             << endl;
    }

    return 0;
}

