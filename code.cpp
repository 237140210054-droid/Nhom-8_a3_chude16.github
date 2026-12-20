// phần 2: Trần Thị Thủy Tiên

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <iomanip>

using namespace std;


class GiamKhao {
private:
    string maGK;
    string tenGK;
    double diem;
    double trongSo;

public:
    GiamKhao(string ma, string ten, double d, double ts = 1)
        : maGK(ma), tenGK(ten), diem(d), trongSo(ts) {}

    string getMaGK() const {
        return maGK;
    }

    string getTenGK() const {
        return tenGK;
    }

    double getDiem() const {
        return diem;
    }

    double getTrongSo() const {
        return trongSo;
    }

    void hienThi() const {
        cout << tenGK << " - Diem: " << diem
             << " - Trong so: " << trongSo << endl;
    }
};


class CachTinhDiem {
public:
    virtual double tinhDiem(
        const vector<GiamKhao>& dsGK
    ) const = 0;

    virtual string tenCachTinh() const = 0;

    virtual ~CachTinhDiem() {}
};


class TongDiem : public CachTinhDiem {
public:
    double tinhDiem(
        const vector<GiamKhao>& dsGK
    ) const override {
        double tong = 0;

        for (const auto& gk : dsGK) {
            tong += gk.getDiem();
        }

        return tong;
    }

    string tenCachTinh() const override {
        return "Tong diem";
    }
};


class BoCaoThap : public CachTinhDiem {
public:
    double tinhDiem(
        const vector<GiamKhao>& dsGK
    ) const override {

        if (dsGK.empty()) return 0;

        double tong = 0;
        double caoNhat = dsGK[0].getDiem();
        double thapNhat = dsGK[0].getDiem();

        for (const auto& gk : dsGK) {
            double d = gk.getDiem();

            tong += d;

            if (d > caoNhat)
                caoNhat = d;

            if (d < thapNhat)
                thapNhat = d;
        }

        if (dsGK.size() < 3)
            return tong / dsGK.size();

        return (tong - caoNhat - thapNhat)
               / (dsGK.size() - 2);
    }

    string tenCachTinh() const override {
        return "Bo diem cao nhat va thap nhat";
    }
};


class TrungBinhTrongSo : public CachTinhDiem {
public:
    double tinhDiem(
        const vector<GiamKhao>& dsGK
    ) const override {

        double tongDiem = 0;
        double tongTrongSo = 0;

        for (const auto& gk : dsGK) {
            tongDiem += gk.getDiem()
                        * gk.getTrongSo();

            tongTrongSo += gk.getTrongSo();
        }

        if (tongTrongSo == 0)
            return 0;

        return tongDiem / tongTrongSo;
    }

    string tenCachTinh() const override {
        return "Trung binh co trong so";
    }
};



class VongThi {
protected:
    string tenVong;
    double diemToiDa;

    vector<GiamKhao> dsGK;

    unique_ptr<CachTinhDiem> cachTinh;

public:
    VongThi(
        string ten,
        double maxDiem,
        unique_ptr<CachTinhDiem> ct
    ) : tenVong(ten),
        diemToiDa(maxDiem),
        cachTinh(move(ct)) {}

    // Them giam khao
    void themGiamKhao(const GiamKhao& gk) {
        dsGK.push_back(gk);
    }

    // Ham ao cham diem
    virtual double chamDiem() const {
        if (!cachTinh)
            return 0;

        return cachTinh->tinhDiem(dsGK);
    }

    // Ham ao dieu kien di tiep
    virtual bool dieuKienDi(
        double diem,
        int hang = 0
    ) const = 0;

    // Hien thi thong tin vong thi
    virtual void hienThi() const {
        cout << "\nVong thi: " << tenVong << endl;

        cout << "Cach tinh diem: "
             << cachTinh->tenCachTinh() << endl;

        cout << "Danh sach giam khao:\n";

        for (const auto& gk : dsGK) {
            gk.hienThi();
        }

        cout << "Diem vong thi: "
             << chamDiem() << endl;
    }

    virtual ~VongThi() {}
};


class VongTracNghiem : public VongThi {
public:
    VongTracNghiem(
        unique_ptr<CachTinhDiem> ct
    ) : VongThi("Vong trac nghiem", 100, move(ct)) {}

    double chamDiem() const override {
        return VongThi::chamDiem();
    }

    bool dieuKienDi(
        double diem,
        int hang = 0
    ) const override {

        return diem >= 70;
    }
};



class VongThucHanh : public VongThi {
public:
    VongThucHanh(
        unique_ptr<CachTinhDiem> ct
    ) : VongThi("Vong thuc hanh", 100, move(ct)) {}

    double chamDiem() const override {
        return VongThi::chamDiem();
    }

    bool dieuKienDi(
        double diem,
        int hang = 0
    ) const override {

        // Chi 10 thi sinh dung dau duoc di tiep
        return hang >= 1 && hang <= 10;
    }
};


class VongChungKet : public VongThi {
public:
    VongChungKet(
        unique_ptr<CachTinhDiem> ct
    ) : VongThi("Vong chung ket", 100, move(ct)) {}

    double chamDiem() const override {
        return VongThi::chamDiem();
    }

    bool dieuKienDi(
        double diem,
        int hang = 0
    ) const override {

        // Dat tu 70 diem tro len
        return diem >= 70;
    }
};


class VongThiFactory {
public:
    static unique_ptr<VongThi> taoVongThi(
        int loai,
        unique_ptr<CachTinhDiem> ct
    ) {

        switch (loai) {

            case 1:
                return make_unique<VongTracNghiem>(
                    move(ct)
                );

            case 2:
                return make_unique<VongThucHanh>(
                    move(ct)
                );

            case 3:
                return make_unique<VongChungKet>(
                    move(ct)
                );

            default:
                cout << "Loai vong thi khong hop le!\n";
                return nullptr;
        }
    }
};


int main() {

    cout << fixed << setprecision(2);

    // Tao vong trac nghiem
    auto vong1 = VongThiFactory::taoVongThi(
        1,
        make_unique<TongDiem>()
    );

    // Tao vong thuc hanh
    auto vong2 = VongThiFactory::taoVongThi(
        2,
        make_unique<BoCaoThap>()
    );

    // Tao vong chung ket
    auto vong3 = VongThiFactory::taoVongThi(
        3,
        make_unique<TrungBinhTrongSo>()
    );

    // Them giam khao cho vong 1
    vong1->themGiamKhao(
        GiamKhao("GK01", "Nguyen Van A", 80)
    );

    vong1->themGiamKhao(
        GiamKhao("GK02", "Tran Van B", 85)
    );

    vong1->themGiamKhao(
        GiamKhao("GK03", "Le Van C", 90)
    );

    // Them giam khao cho vong 2
    vong2->themGiamKhao(
        GiamKhao("GK04", "Nguyen Van D", 75)
    );

    vong2->themGiamKhao(
        GiamKhao("GK05", "Tran Van E", 85)
    );

    vong2->themGiamKhao(
        GiamKhao("GK06", "Le Van F", 95)
    );

    // Them giam khao cho vong 3
    vong3->themGiamKhao(
        GiamKhao("GK07", "Nguyen Van G", 80, 1)
    );

    vong3->themGiamKhao(
        GiamKhao("GK08", "Tran Van H", 90, 2)
    );

    vong3->themGiamKhao(
        GiamKhao("GK09", "Le Van I", 85, 1)
    );

    // Danh sach cac vong thi
    vector<VongThi*> dsVong = {
        vong1.get(),
        vong2.get(),
        vong3.get()
    };

    // Duyet va kiem tra tung vong thi
    for (int i = 0; i < dsVong.size(); i++) {

        cout << "\n========== VONG THI "
             << i + 1 << " ==========\n";

        dsVong[i]->hienThi();

        double diem = dsVong[i]->chamDiem();

        if (i == 1) {
            cout << "Xet dieu kien: Top 10\n";

            if (dsVong[i]->dieuKienDi(diem, 5))
                cout << "Du dieu kien di tiep!\n";
            else
                cout << "Khong du dieu kien!\n";
        }
        else {
            cout << "Xet dieu kien: Diem >= 70\n";

            if (dsVong[i]->dieuKienDi(diem))
                cout << "Du dieu kien di tiep!\n";
            else
                cout << "Khong du dieu kien!\n";
        }
    }

    return 0;
}

// phần 4:Trần thị minh thu
#include <iostream>
#include <vector>
#include <algorithm>
#include <string>

using namespace std;

class GiaiThi {
private:
    string tenGiaiThi;
    vector<ThiSinh*> dsThiSinh;     
    vector<VongThi*> dsVongThi;    
    vector<GiamKhao*> dsGiamKhao;  

public:
    GiaiThi(string ten) : tenGiaiThi(ten) {}

    void themThiSinh(ThiSinh* ts) {
        dsThiSinh.push_back(ts);
    }

    void themVongThi(VongThi* vt) {
        dsVongThi.push_back(vt);
    }

    void themGiamKhao(GiamKhao* gk) {
        dsGiamKhao.push_back(gk);
    }

    void toChucVongThi(int indexVong) {
        if (indexVong < 0 || indexVong >= dsVongThi.size()) return;
        VongThi* vongHienTai = dsVongThi[indexVong];
        
        cout << "\n--- BAT DAU VONG THI: " << vongHienTai->getTenVong() << " ---\n";
        
        for (ThiSinh* ts : dsThiSinh) {
            vongHienTai->chamDiem(ts, dsGiamKhao); 
        }

        if (indexVong < dsVongThi.size() - 1) {
            vector<ThiSinh*> dsDiTiep;
            for (ThiSinh* ts : dsThiSinh) {
                if (vongHienTai->dieuKienDi(ts)) { 
                    dsDiTiep.push_back(ts);
                }
            }
            dsThiSinh = dsDiTiep;
            cout << "So thi sinh lot vao vong sau: " << dsThiSinh.size() << endl;
        }
    }

    void xepHangChungCuoc() {
        sort(dsThiSinh.begin(), dsThiSinh.end(), [](ThiSinh* a, ThiSinh* b) {
            return *a > *b; 
        });

        cout << "\n=== BANG XEP HANG CHUNG CUOC: " << tenGiaiThi << " ===\n";
        int hangHienTai = 1;
        for (size_t i = 0; i < dsThiSinh.size(); ++i) {
            if (i > 0 && dsThiSinh[i]->getTongDiem() < dsThiSinh[i - 1]->getTongDiem()) {
                hangHienTai = i + 1;
            }
            cout << "Hang " << hangHienTai << ": ";
            dsThiSinh[i]->xuatThongTin(); 
        }
    }
};

//Phần 5: Trịnh Thu Thảo

#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <memory>
#include <algorithm>
#include <limits>

using namespace std;

// =============================
// 1. HAM KIEM TRA DU LIEU NHAP
// =============================

string nhapChuoi(const string& thongBao) {
    string s;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        if (!s.empty() && s.find_first_not_of(" \t") != string::npos) {
            return s;
        }

        cout << "Loi: Khong duoc de trong!\n";
    }
}

int nhapSoNguyen(const string& thongBao, int min, int max) {
    string s;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        try {
            size_t pos;
            int n = stoi(s, &pos);

            if (pos != s.size()) {
                throw invalid_argument("Sai dinh dang");
            }

            if (n < min || n > max) {
                cout << "Loi: Gia tri phai tu "
                     << min << " den " << max << "!\n";
                continue;
            }

            return n;
        }
        catch (...) {
            cout << "Loi: Vui long nhap mot so nguyen hop le!\n";
        }
    }
}

double nhapDiem(const string& thongBao) {
    string s;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        try {
            size_t pos;
            double diem = stod(s, &pos);

            if (pos != s.size() || !isfinite(diem)) {
                throw invalid_argument("Sai dinh dang");
            }

            if (diem < 0 || diem > 100) {
                cout << "Loi: Diem phai tu 0 den 100!\n";
                continue;
            }

            return diem;
        }
        catch (...) {
            cout << "Loi: Diem phai la mot so hop le!\n";
        }
    }
}

// =============================
// 2. LOP THI SINH
// =============================

class ThiSinh {
protected:
    string ma;
    string ten;
    vector<double> diemGiamKhao;
    double diemTongHop;

public:
    ThiSinh(string ma, string ten) {
        this->ma = ma;
        this->ten = ten;
        diemTongHop = 0;
    }

    virtual ~ThiSinh() {}

    string getMa() const {
        return ma;
    }

    string getTen() const {
        return ten;
    }

    double getDiem() const {
        return diemTongHop;
    }

    void nhapDiem(vector<double> diem) {
        diemGiamKhao = diem;
    }

    vector<double> getDiemGiamKhao() const {
        return diemGiamKhao;
    }

    void setDiemTongHop(double diem) {
        diemTongHop = diem;
    }

    virtual string loaiThiSinh() const = 0;

    // Xep diem giam dan
    bool operator<(const ThiSinh& other) const {
        if (fabs(diemTongHop - other.diemTongHop) > 1e-9) {
            return diemTongHop > other.diemTongHop;
        }
        return ma < other.ma;
    }
};

class ThiSinhCaNhan : public ThiSinh {
public:
    ThiSinhCaNhan(string ma, string ten)
        : ThiSinh(ma, ten) {}

    string loaiThiSinh() const override {
        return "Ca nhan";
    }
};

class ThiSinhDoi : public ThiSinh {
public:
    ThiSinhDoi(string ma, string ten)
        : ThiSinh(ma, ten) {}

    string loaiThiSinh() const override {
        return "Doi thi";
    }
};

// =============================
// 3. CAC PHUONG PHAP TINH DIEM
// STRATEGY PATTERN
// =============================

class CachTinhDiem {
public:
    virtual ~CachTinhDiem() {}

    virtual double tinhDiem(
        const vector<double>& diem,
        const vector<double>& trongSo
    ) const = 0;

    virtual double nguongDat(int soGiamKhao) const = 0;

    virtual string tenPhuongPhap() const = 0;
};

// Phuong phap 1: Tong diem
class TongDiem : public CachTinhDiem {
public:
    double tinhDiem(
        const vector<double>& diem,
        const vector<double>& trongSo
    ) const override {

        double tong = 0;

        for (double d : diem) {
            tong += d;
        }

        return tong;
    }

    double nguongDat(int soGiamKhao) const override {
        return 70.0 * soGiamKhao;
    }

    string tenPhuongPhap() const override {
        return "Tong diem";
    }
};

// Phuong phap 2: Bo diem cao nhat va thap nhat
class BoCaoThap : public CachTinhDiem {
public:
    double tinhDiem(
        const vector<double>& diem,
        const vector<double>& trongSo
    ) const override {

        if (diem.size() < 3) {
            throw runtime_error(
                "Can it nhat 3 giam khao de bo diem cao nhat va thap nhat!"
            );
        }

        vector<double> ds = diem;
        sort(ds.begin(), ds.end());

        double tong = 0;

        for (int i = 1; i < (int)ds.size() - 1; i++) {
            tong += ds[i];
        }

        return tong / (ds.size() - 2);
    }

    double nguongDat(int soGiamKhao) const override {
        return 70;
    }

    string tenPhuongPhap() const override {
        return "Bo diem cao nhat va thap nhat";
    }
};

// Phuong phap 3: Trung binh co trong so
class TrungBinhTrongSo : public CachTinhDiem {
public:
    double tinhDiem(
        const vector<double>& diem,
        const vector<double>& trongSo
    ) const override {

        if (diem.size() != trongSo.size() || diem.empty()) {
            throw runtime_error("Du lieu diem va trong so khong hop le!");
        }

        double tongDiem = 0;
        double tongTrongSo = 0;

        for (int i = 0; i < (int)diem.size(); i++) {
            tongDiem += diem[i] * trongSo[i];
            tongTrongSo += trongSo[i];
        }

        if (tongTrongSo <= 0) {
            throw runtime_error("Tong trong so phai lon hon 0!");
        }

        return tongDiem / tongTrongSo;
    }

    double nguongDat(int soGiamKhao) const override {
        return 70;
    }

    string tenPhuongPhap() const override {
        return "Trung binh co trong so";
    }
};

// =============================
// 4. LOP QUAN LY CUOC THI
// =============================

class QuanLyCuocThi {
private:
    vector<unique_ptr<ThiSinh>> danhSach;
    vector<string> tenGiamKhao;
    vector<double> trongSo;

    unique_ptr<CachTinhDiem> cachTinh;

    int soThuTu = 1;

public:

    // Dang ky thi sinh
    void dangKyThiSinh() {
        cout << "\n===== DANG KY THI SINH =====\n";

        int loai = nhapSoNguyen(
            "1. Thi sinh ca nhan\n"
            "2. Thi sinh doi\n"
            "Chon loai: ", 1, 2
        );

        string ten = nhapChuoi("Nhap ten thi sinh/doi: ");

        string ma = "TS" + to_string(soThuTu++);

        if (loai == 1) {
            danhSach.push_back(
                make_unique<ThiSinhCaNhan>(ma, ten)
            );
        }
        else {
            danhSach.push_back(
                make_unique<ThiSinhDoi>(ma, ten)
            );
        }

        cout << "Dang ky thanh cong! Ma thi sinh: "
             << ma << "\n";
    }

    // Nhap danh sach giam khao va diem
    void nhapDiemGiamKhao() {
        if (danhSach.empty()) {
            cout << "Chua co thi sinh nao!\n";
            return;
        }

        int soGK = nhapSoNguyen(
            "Nhap so luong giam khao (1-20): ", 1, 20
        );

        tenGiamKhao.clear();
        trongSo.clear();

        cout << "\n===== NHAP THONG TIN GIAM KHAO =====\n";

        for (int i = 0; i < soGK; i++) {
            cout << "\nGiam khao " << i + 1 << ":\n";

            string ten = nhapChuoi("Ten giam khao: ");

            double ts = nhapDiem(
                "Trong so (1-100): "
            );

            while (ts == 0) {
                cout << "Trong so phai lon hon 0!\n";
                ts = nhapDiem("Nhap lai trong so: ");
            }

            tenGiamKhao.push_back(ten);
            trongSo.push_back(ts);
        }

        for (auto& ts : danhSach) {
            vector<double> diem;

            cout << "\nNhap diem cho " << ts->getTen()
                 << " (" << ts->getMa() << ")\n";

            for (int j = 0; j < soGK; j++) {
                double d = nhapDiem(
                    "Diem cua " + tenGiamKhao[j] + ": "
                );

                diem.push_back(d);
            }

            ts->nhapDiem(diem);
        }

        cout << "\nDa nhap diem thanh cong!\n";
    }

    // Chon phuong phap tinh diem
    void chonCachTinhDiem() {
        if (tenGiamKhao.empty()) {
            cout << "Hay nhap diem giam khao truoc!\n";
            return;
        }

        cout << "\n===== CHON CACH TINH DIEM =====\n";
        cout << "1. Tong diem\n";
        cout << "2. Bo diem cao nhat va thap nhat\n";
        cout << "3. Trung binh co trong so\n";

        int chon = nhapSoNguyen("Lua chon: ", 1, 3);

        try {
            if (chon == 1) {
                cachTinh = make_unique<TongDiem>();
            }
            else if (chon == 2) {
                if (tenGiamKhao.size() < 3) {
                    throw runtime_error(
                        "Phuong phap nay can it nhat 3 giam khao!"
                    );
                }

                cachTinh = make_unique<BoCaoThap>();
            }
            else {
                cachTinh = make_unique<TrungBinhTrongSo>();
            }

            tinhDiemTatCa();

            cout << "Da chon: "
                 << cachTinh->tenPhuongPhap() << "\n";
        }
        catch (const exception& e) {
            cout << "Loi: " << e.what() << "\n";
        }
    }

    // Tinh diem cho tat ca thi sinh
    void tinhDiemTatCa() {
        if (!cachTinh) {
            return;
        }

        for (auto& ts : danhSach) {
            double diem = cachTinh->tinhDiem(
                ts->getDiemGiamKhao(),
                trongSo
            );

            ts->setDiemTongHop(diem);
        }
    }

    // Kiem tra dieu kien di tiep
    void xacDinhThiSinhDiTiep() {
        if (!kiemTraDuLieuDiem()) {
            return;
        }

        tinhDiemTatCa();

        double nguong = cachTinh->nguongDat(
            (int)tenGiamKhao.size()
        );

        cout << "\n===== DANH SACH THI SINH DI TIEP =====\n";

        int dem = 0;

        for (const auto& ts : danhSach) {
            if (ts->getDiem() >= nguong) {
                cout << ts->getMa() << " - "
                     << ts->getTen()
                     << " - Diem: "
                     << fixed << setprecision(2)
                     << ts->getDiem() << "\n";
                dem++;
            }
        }

        if (dem == 0) {
            cout << "Khong co thi sinh nao du dieu kien!\n";
        }
    }

    // Kiem tra du lieu truoc khi xep hang
    bool kiemTraDuLieuDiem() const {
        if (danhSach.empty()) {
            cout << "Danh sach thi sinh dang rong!\n";
            return false;
        }

        if (tenGiamKhao.empty()) {
            cout << "Chua nhap diem giam khao!\n";
            return false;
        }

        if (!cachTinh) {
            cout << "Chua chon cach tinh diem!\n";
            return false;
        }

        for (const auto& ts : danhSach) {
            if (ts->getDiemGiamKhao().size()
                != tenGiamKhao.size()) {

                cout << "Thieu diem cua thi sinh "
                     << ts->getTen() << "!\n";
                return false;
            }
        }

        return true;
    }

    // Tao danh sach xep hang
    vector<ThiSinh*> layDanhSachXepHang() {
        tinhDiemTatCa();

        vector<ThiSinh*> ds;

        for (auto& ts : danhSach) {
            ds.push_back(ts.get());
        }

        sort(ds.begin(), ds.end(),
            [](const ThiSinh* a, const ThiSinh* b) {
                return *a < *b;
            }
        );

        return ds;
    }

    // Hien thi bang xep hang
    void bangXepHang() {
        if (!kiemTraDuLieuDiem()) {
            return;
        }

        vector<ThiSinh*> ds = layDanhSachXepHang();

        cout << "\n================ BANG XEP HANG ================\n";

        cout << left
             << setw(10) << "Hang"
             << setw(12) << "Ma"
             << setw(25) << "Ten thi sinh/doi"
             << setw(15) << "Loai"
             << setw(12) << "Diem" << "\n";

        cout << string(74, '-') << "\n";

        int hang = 1;

        for (int i = 0; i < (int)ds.size(); i++) {

            // Xu ly dong hang
            if (i > 0 &&
                fabs(ds[i]->getDiem() -
                     ds[i - 1]->getDiem()) > 1e-9) {
                hang = i + 1;
            }

            cout << left
                 << setw(10) << hang
                 << setw(12) << ds[i]->getMa()
                 << setw(25) << ds[i]->getTen()
                 << setw(15) << ds[i]->loaiThiSinh()
                 << fixed << setprecision(2)
                 << ds[i]->getDiem() << "\n";
        }
    }

    // Xuat ket qua ra file
    void xuatKetQua() {
        if (!kiemTraDuLieuDiem()) {
            return;
        }

        vector<ThiSinh*> ds = layDanhSachXepHang();

        ofstream file("ket_qua_cuoc_thi.txt");

        if (!file.is_open()) {
            cout << "Khong the mo file de ghi ket qua!\n";
            return;
        }

        file << "KET QUA CUOC THI\n";
        file << "Phuong phap tinh diem: "
             << cachTinh->tenPhuongPhap() << "\n\n";

        file << left
             << setw(10) << "Hang"
             << setw(12) << "Ma"
             << setw(25) << "Ten thi sinh/doi"
             << setw(15) << "Loai"
             << setw(12) << "Diem" << "\n";

        int hang = 1;

        for (int i = 0; i < (int)ds.size(); i++) {

            if (i > 0 &&
                fabs(ds[i]->getDiem() -
                     ds[i - 1]->getDiem()) > 1e-9) {
                hang = i + 1;
            }

            file << left
                 << setw(10) << hang
                 << setw(12) << ds[i]->getMa()
                 << setw(25) << ds[i]->getTen()
                 << setw(15) << ds[i]->loaiThiSinh()
                 << fixed << setprecision(2)
                 << ds[i]->getDiem() << "\n";
        }

        file.close();

        cout << "Xuat ket qua thanh cong!\n";
        cout << "Ten file: ket_qua_cuoc_thi.txt\n";
    }
};

// =============================
// 5. MENU CHUONG TRINH
// =============================

void hienThiMenu() {
    cout << "\n";
    cout << "========================================\n";
    cout << "       QUAN LY CUOC THI VA CHAM DIEM\n";
    cout << "========================================\n";
    cout << "1. Dang ky thi sinh\n";
    cout << "2. Nhap diem giam khao\n";
    cout << "3. Chon cach tinh diem\n";
    cout << "4. Xac dinh thi sinh di tiep\n";
    cout << "5. Hien thi bang xep hang\n";
    cout << "6. Xuat ket qua\n";
    cout << "0. Thoat chuong trinh\n";
    cout << "========================================\n";
}

int main() {
    QuanLyCuocThi ql;
    int luaChon;

    do {
        hienThiMenu();

        luaChon = nhapSoNguyen("Nhap lua chon: ", 0, 6);

        switch (luaChon) {
        case 1:
            ql.dangKyThiSinh();
            break;

        case 2:
            ql.nhapDiemGiamKhao();
            break;

        case 3:
            ql.chonCachTinhDiem();
            break;

        case 4:
            ql.xacDinhThiSinhDiTiep();
            break;

        case 5:
            ql.bangXepHang();
            break;

        case 6:
            ql.xuatKetQua();
            break;

        case 0:
            cout << "Da thoat chuong trinh!\n";
            break;
        }

    } while (luaChon != 0);

    return 0;
}
//end




