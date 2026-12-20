
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <map>
#include <set>
#include <fstream>
#include <sstream>
#include <cmath>
#include <utility>

using namespace std;

// ==================================================
// PHAN 1: CAC HAM KIEM TRA DU LIEU NHAP
// ==================================================

int nhapSo(string thongBao, int min, int max) {
    string s;
    int n;
    char c;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        stringstream ss(s);

        if (ss >> n && !(ss >> c) &&
            n >= min && n <= max) {
            return n;
        }

        cout << "Du lieu khong hop le! Nhap lai.\n";
    }
}

double nhapSoThuc(string thongBao, double min, double max) {
    string s;
    double n;
    char c;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        stringstream ss(s);

        if (ss >> n && !(ss >> c) &&
            isfinite(n) && n >= min && n <= max) {
            return n;
        }

        cout << "Du lieu khong hop le! Nhap lai.\n";
    }
}

string nhapChuoi(string thongBao) {
    string s;

    while (true) {
        cout << thongBao;
        getline(cin, s);

        if (!s.empty())
            return s;

        cout << "Khong duoc de trong!\n";
    }
}

// ==================================================
// PHAN 2: LOP THI SINH VA KE THUA
// ==================================================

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
        maThiSinh = nhapChuoi("Nhap ma thi sinh: ");
        tenThiSinh = nhapChuoi("Nhap ten thi sinh: ");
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

    string getMaThiSinh() const {
        return maThiSinh;
    }

    string getTenThiSinh() const {
        return tenThiSinh;
    }

    void setXepHang(int hang) {
        xepHang = hang;
    }

    bool operator>(const ThiSinh& other) const {
        return tongDiem > other.tongDiem;
    }

    bool operator==(const ThiSinh& other) const {
        return fabs(tongDiem - other.tongDiem) < 0.000001;
    }

    bool operator<(const ThiSinh& other) const {
        return tongDiem < other.tongDiem;
    }
};

// So sanh diem giam dan
struct SoSanhDiemGiamDan {
    bool operator()(const pair<ThiSinh*, double>& a,
                    const pair<ThiSinh*, double>& b) const {
        if (fabs(a.second - b.second) > 0.000001)
            return a.second > b.second;

        return a.first->getMaThiSinh() <
               b.first->getMaThiSinh();
    }
};

// So sanh thi sinh giam dan theo tong diem
struct SoSanhThiSinhGiamDan {
    bool operator()(ThiSinh* a, ThiSinh* b) const {
        if (*a == *b)
            return a->getMaThiSinh() <
                   b->getMaThiSinh();

        return *b < *a;
    }
};

// Thi sinh ca nhan
class ThiSinhCaNhan : public ThiSinh {
private:
    string ngaySinh;
    string truong;

public:
    ThiSinhCaNhan() : ThiSinh() {}

    void nhap() {
        ThiSinh::nhap();

        ngaySinh = nhapChuoi("Nhap ngay sinh: ");
        truong = nhapChuoi("Nhap truong: ");
    }

    void xuat() const {
        cout << "\n--- THI SINH CA NHAN ---\n";
        ThiSinh::xuat();
        cout << "Ngay sinh: " << ngaySinh << endl;
        cout << "Truong: " << truong << endl;
    }
};

// Thi sinh doi
class ThiSinhDoi : public ThiSinh {
private:
    vector<string> thanhVien;
    int soLuong;

public:
    ThiSinhDoi() : ThiSinh(), soLuong(0) {}

    void nhap() {
        ThiSinh::nhap();

        soLuong = nhapSo(
            "Nhap so luong thanh vien (1-20): ", 1, 20
        );

        thanhVien.clear();

        for (int i = 0; i < soLuong; i++) {
            cout << "Thanh vien " << i + 1 << ":\n";
            thanhVien.push_back(
                nhapChuoi("Nhap ten thanh vien: ")
            );
        }
    }

    void xuat() const {
        cout << "\n--- THI SINH DOI ---\n";
        ThiSinh::xuat();

        cout << "So luong thanh vien: " << soLuong << endl;
        cout << "Danh sach thanh vien:\n";

        for (int i = 0; i < thanhVien.size(); i++) {
            cout << i + 1 << ". "
                 << thanhVien[i] << endl;
        }
    }
};

// ==================================================
// PHAN 3: LOP GIAM KHAO VA CHIEN LUOC TINH DIEM
// ==================================================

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

    string getTen() const {
        return ten;
    }

    double getDiem() const {
        return diem;
    }

    double getTrongSo() const {
        return trongSo;
    }
};

// Lop truu tuong CachTinhDiem
class CachTinhDiem {
public:
    virtual double tinhDiem(
        const vector<GiamKhao>& ds
    ) = 0;

    virtual string getTenCachTinh() const = 0;

    virtual ~CachTinhDiem() {}
};

// Cach 1: Tinh tong diem
class TongDiem : public CachTinhDiem {
public:
    double tinhDiem(
        const vector<GiamKhao>& ds
    ) {
        double tong = 0;

        for (int i = 0; i < ds.size(); i++) {
            tong += ds[i].getDiem();
        }

        return tong;
    }

    string getTenCachTinh() const {
        return "Tong diem";
    }
};

// Cach 2: Bo diem cao nhat va thap nhat
class BoCaoThap : public CachTinhDiem {
public:
    double tinhDiem(
        const vector<GiamKhao>& ds
    ) {
        if (ds.size() < 3)
            return -1;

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

        return (tong - caoNhat - thapNhat)
               / (ds.size() - 2);
    }

    string getTenCachTinh() const {
        return "Bo diem cao nhat va thap nhat";
    }
};

// Cach 3: Trung binh co trong so
class TrungBinhTrongSo : public CachTinhDiem {
public:
    double tinhDiem(
        const vector<GiamKhao>& ds
    ) {
        double tongDiem = 0;
        double tongTrongSo = 0;

        for (int i = 0; i < ds.size(); i++) {
            tongDiem += ds[i].getDiem()
                        * ds[i].getTrongSo();

            tongTrongSo += ds[i].getTrongSo();
        }

        if (tongTrongSo <= 0)
            return -1;

        return tongDiem / tongTrongSo;
    }

    string getTenCachTinh() const {
        return "Trung binh co trong so";
    }
};

// ==================================================
// PHAN 4: LOP VONG THI VA FACTORY
// ==================================================

class VongThi {
protected:
    string tenVong;
    map<string, vector<GiamKhao> > bangDiem;

public:
    VongThi(string ten) {
        tenVong = ten;
    }

    virtual ~VongThi() {}

    virtual double chamDiem(
        const vector<GiamKhao>& ds,
        CachTinhDiem* cachTinh
    ) = 0;

    virtual bool dieuKienDi(
        double diem, int hang
    ) = 0;

    virtual void caiDatDieuKien() = 0;

    string getTenVong() const {
        return tenVong;
    }

    void nhapDiem(
        string ma,
        const vector<GiamKhao>& ds
    ) {
        bangDiem[ma] = ds;
    }

    bool daNhapDiem(string ma) const {
        return bangDiem.find(ma) != bangDiem.end();
    }

    double tinhDiemThiSinh(
        string ma,
        CachTinhDiem* cachTinh
    ) {
        if (!daNhapDiem(ma))
            return -1;

        return chamDiem(bangDiem[ma], cachTinh);
    }

    void xoaTatCaDiem() {
        bangDiem.clear();
    }
};

// Vong trac nghiem
class VongTracNghiem : public VongThi {
private:
    double nguongDiem;

public:
    VongTracNghiem()
        : VongThi("Vong trac nghiem") {
        nguongDiem = 70;
    }

    double chamDiem(
        const vector<GiamKhao>& ds,
        CachTinhDiem* cachTinh
    ) {
        return cachTinh->tinhDiem(ds);
    }

    bool dieuKienDi(double diem, int hang) {
        return diem >= nguongDiem;
    }

    void caiDatDieuKien() {
        nguongDiem = nhapSoThuc(
            "Nhap diem toi thieu de qua vong (0-100): ",
            0, 100
        );
    }
};

// Vong thuc hanh
class VongThucHanh : public VongThi {
private:
    int soLuongTop;

public:
    VongThucHanh()
        : VongThi("Vong thuc hanh") {
        soLuongTop = 10;
    }

    double chamDiem(
        const vector<GiamKhao>& ds,
        CachTinhDiem* cachTinh
    ) {
        return cachTinh->tinhDiem(ds);
    }

    bool dieuKienDi(double diem, int hang) {
        return hang <= soLuongTop;
    }

    void caiDatDieuKien() {
        soLuongTop = nhapSo(
            "Nhap so thi sinh duoc di tiep (1-100): ",
            1, 100
        );
    }
};

// Vong chung ket
class VongChungKet : public VongThi {
private:
    double nguongDiem;

public:
    VongChungKet()
        : VongThi("Vong chung ket") {
        nguongDiem = 70;
    }

    double chamDiem(
        const vector<GiamKhao>& ds,
        CachTinhDiem* cachTinh
    ) {
        return cachTinh->tinhDiem(ds);
    }

    bool dieuKienDi(double diem, int hang) {
        return diem >= nguongDiem;
    }

    void caiDatDieuKien() {
        nguongDiem = nhapSoThuc(
            "Nhap diem toi thieu de dat chuan (0-100): ",
            0, 100
        );
    }
};

// Factory tao vong thi
class VongThiFactory {
public:
    static VongThi* taoVongThi(int loai) {
        switch (loai) {
            case 1:
                return new VongTracNghiem();

            case 2:
                return new VongThucHanh();

            case 3:
                return new VongChungKet();

            default:
                return NULL;
        }
    }
};

// ==================================================
// PHAN 5: LOP GIAITHI - QUAN LY CUOC THI
// ==================================================

class GiaiThi {
private:
    vector<ThiSinh*> dsThiSinh;
    vector<VongThi*> dsVongThi;

    CachTinhDiem* cachTinh;

    // Danh sach thi sinh duoc di tiep tung vong
    vector<set<string> > dsDiTiep;

public:
    GiaiThi() {
        cachTinh = new TongDiem();

        dsVongThi.push_back(
            VongThiFactory::taoVongThi(1)
        );

        dsVongThi.push_back(
            VongThiFactory::taoVongThi(2)
        );

        dsVongThi.push_back(
            VongThiFactory::taoVongThi(3)
        );

        dsDiTiep.resize(3);
    }

    ~GiaiThi() {
        for (int i = 0; i < dsThiSinh.size(); i++)
            delete dsThiSinh[i];

        for (int i = 0; i < dsVongThi.size(); i++)
            delete dsVongThi[i];

        delete cachTinh;
    }

    // Tim thi sinh theo ma
    ThiSinh* timThiSinh(string ma) {
        for (int i = 0; i < dsThiSinh.size(); i++) {
            if (dsThiSinh[i]->getMaThiSinh() == ma)
                return dsThiSinh[i];
        }

        return NULL;
    }

    // --------------------------------------------------
    // Dang ky thi sinh
    // --------------------------------------------------

    void dangKyThiSinh() {
        cout << "\n===== DANG KY THI SINH =====\n";
        cout << "1. Thi sinh ca nhan\n";
        cout << "2. Thi sinh doi\n";

        int loai = nhapSo(
            "Chon loai thi sinh: ", 1, 2
        );

        ThiSinh* ts;

        if (loai == 1)
            ts = new ThiSinhCaNhan();
        else
            ts = new ThiSinhDoi();

        ts->nhap();

        if (timThiSinh(ts->getMaThiSinh()) != NULL) {
            cout << "Ma thi sinh da ton tai!\n";
            delete ts;
            return;
        }

        dsThiSinh.push_back(ts);

        cout << "Dang ky thanh cong!\n";
    }

    // --------------------------------------------------
    // Nhap diem giam khao
    // --------------------------------------------------

    void nhapDiemGiamKhao() {
        if (dsThiSinh.empty()) {
            cout << "Chua co thi sinh!\n";
            return;
        }

        cout << "\n===== CHON VONG THI =====\n";

        for (int i = 0; i < dsVongThi.size(); i++) {
            cout << i + 1 << ". "
                 << dsVongThi[i]->getTenVong()
                 << endl;
        }

        int vong = nhapSo(
            "Chon vong thi: ", 1, 3
        ) - 1;

        // Kiem tra dieu kien tham gia vong sau
        if (vong > 0 && dsDiTiep[vong].empty()) {
            cout << "Chua co danh sach thi sinh duoc di tiep "
                 << "tu vong truoc!\n";
            return;
        }

        cout << "\n===== DANH SACH THI SINH =====\n";

        vector<ThiSinh*> dsHopLe;

        for (int i = 0; i < dsThiSinh.size(); i++) {
            if (vong == 0 ||
                dsDiTiep[vong].count(
                    dsThiSinh[i]->getMaThiSinh()
                )) {

                dsHopLe.push_back(dsThiSinh[i]);

                cout << dsHopLe.size() << ". "
                     << dsThiSinh[i]->getMaThiSinh()
                     << " - "
                     << dsThiSinh[i]->getTenThiSinh()
                     << endl;
            }
        }

        if (dsHopLe.empty()) {
            cout << "Khong co thi sinh duoc tham gia vong nay!\n";
            return;
        }

        int stt = nhapSo(
            "Chon thi sinh: ",
            1, dsHopLe.size()
        ) - 1;

        string ma = dsHopLe[stt]->getMaThiSinh();

        // Xac nhan neu thi sinh da co diem
        if (dsVongThi[vong]->daNhapDiem(ma)) {
            cout << "Thi sinh da co diem o vong nay!\n";

            int chon = nhapSo(
                "Ban co muon nhap lai diem? (1: Co, 0: Khong): ",
                0, 1
            );

            if (chon == 0) {
                cout << "Da huy thao tac nhap diem.\n";
                return;
            }
        }

        int soGK = nhapSo(
            "Nhap so luong giam khao (1-20): ",
            1, 20
        );

        vector<GiamKhao> dsGK;

        for (int i = 0; i < soGK; i++) {
            cout << "\nGiam khao " << i + 1 << endl;

            string ten = nhapChuoi(
                "Nhap ten giam khao: "
            );

            double diem = nhapSoThuc(
                "Nhap diem (0-100): ",
                0, 100
            );

            double trongSo = nhapSoThuc(
                "Nhap trong so (0.01-100): ",
                0.01, 100
            );

            dsGK.push_back(
                GiamKhao(ten, diem, trongSo)
            );
        }

        dsVongThi[vong]->nhapDiem(ma, dsGK);

        cout << "Nhap diem thanh cong!\n";
    }

    // --------------------------------------------------
    // Chon cach tinh diem
    // --------------------------------------------------

    void chonCachTinhDiem() {
        cout << "\n===== CHON CACH TINH DIEM =====\n";
        cout << "1. Tong diem\n";
        cout << "2. Bo diem cao nhat va thap nhat\n";
        cout << "3. Trung binh co trong so\n";

        int chon = nhapSo(
            "Lua chon: ", 1, 3
        );

        delete cachTinh;

        switch (chon) {
            case 1:
                cachTinh = new TongDiem();
                break;

            case 2:
                cachTinh = new BoCaoThap();
                break;

            case 3:
                cachTinh = new TrungBinhTrongSo();
                break;
        }

        cout << "Da chon: "
             << cachTinh->getTenCachTinh()
             << endl;
    }

    // --------------------------------------------------
    // Cai dat dieu kien qua vong
    // --------------------------------------------------

    void caiDatDieuKienVongThi() {
        cout << "\n===== CAI DAT DIEU KIEN VONG THI =====\n";

        for (int i = 0; i < dsVongThi.size(); i++) {
            cout << i + 1 << ". "
                 << dsVongThi[i]->getTenVong()
                 << endl;
        }

        int vong = nhapSo(
            "Chon vong thi can cai dat: ", 1, 3
        ) - 1;

        dsVongThi[vong]->caiDatDieuKien();

        cout << "Da cap nhat dieu kien cho "
             << dsVongThi[vong]->getTenVong()
             << "!\n";
    }

    // --------------------------------------------------
    // Xac dinh thi sinh di tiep
    // --------------------------------------------------

    void xacDinhThiSinhDiTiep() {
        cout << "\n===== XAC DINH THI SINH DI TIEP =====\n";

        int vong = nhapSo(
            "Chon vong thi (1-3): ", 1, 3
        ) - 1;

        if (vong > 0 && dsDiTiep[vong].empty()) {
            cout << "Chua co danh sach thi sinh duoc di tiep "
                 << "tu vong truoc!\n";
            return;
        }

        vector<pair<ThiSinh*, double> > bangXepHang;

        // Thu thap danh sach thi sinh duoc phep du thi vong nay
        vector<ThiSinh*> dsThamGia;

        for (int i = 0; i < dsThiSinh.size(); i++) {
            ThiSinh* ts = dsThiSinh[i];

            if (vong == 0 ||
                dsDiTiep[vong].count(
                    ts->getMaThiSinh()
                )) {
                dsThamGia.push_back(ts);
            }
        }

        if (dsThamGia.empty()) {
            cout << "Khong co thi sinh tham gia vong nay!\n";
            return;
        }

        // Yeu cau tat ca thi sinh du dieu kien phai co diem
        for (int i = 0; i < dsThamGia.size(); i++) {
            string ma = dsThamGia[i]->getMaThiSinh();

            if (!dsVongThi[vong]->daNhapDiem(ma)) {
                cout << "Thieu diem cua thi sinh: "
                     << dsThamGia[i]->getTenThiSinh()
                     << "\nHay nhap day du diem truoc khi xet ket qua.\n";
                return;
            }
        }

        // Tinh diem tung thi sinh
        for (int i = 0; i < dsThamGia.size(); i++) {
            string ma = dsThamGia[i]->getMaThiSinh();

            double diem = dsVongThi[vong]->tinhDiemThiSinh(
                ma, cachTinh
            );

            if (diem < 0) {
                cout << "Khong the tinh diem cho thi sinh: "
                     << dsThamGia[i]->getTenThiSinh()
                     << endl;
                return;
            }

            bangXepHang.push_back(
                make_pair(dsThamGia[i], diem)
            );
        }

        sort(
            bangXepHang.begin(),
            bangXepHang.end(),
            SoSanhDiemGiamDan()
        );

        // Xoa ket qua cac vong sau neu xet lai vong truoc
        if (vong < 2) {
            dsDiTiep[vong + 1].clear();
            dsVongThi[vong + 1]->xoaTatCaDiem();

            if (vong == 0) {
                dsDiTiep[2].clear();
                dsVongThi[2]->xoaTatCaDiem();
            }
        }

        int hang = 0;
        double diemTruoc = -1;

        cout << "\n===== KET QUA VONG THI =====\n";

        for (int i = 0; i < bangXepHang.size(); i++) {
            double diem = bangXepHang[i].second;

            if (i == 0 ||
                fabs(diem - diemTruoc) > 0.000001) {
                hang = i + 1;
            }

            bool datDieuKien =
                dsVongThi[vong]->dieuKienDi(diem, hang);

            // Luu danh sach di tiep neu chua la chung ket
            if (datDieuKien && vong < 2) {
                dsDiTiep[vong + 1].insert(
                    bangXepHang[i].first->getMaThiSinh()
                );
            }

            cout << bangXepHang[i].first->getTenThiSinh()
                 << " - Diem: "
                 << fixed << setprecision(2) << diem
                 << " - Hang: " << hang;

            if (vong < 2) {
                if (datDieuKien)
                    cout << " - DUOC DI TIEP";
                else
                    cout << " - KHONG DUOC DI TIEP";
            }
            else {
                if (datDieuKien)
                    cout << " - DAT CHUAN CHUNG KET";
                else
                    cout << " - CHUA DAT CHUAN CHUNG KET";
            }

            cout << endl;

            diemTruoc = diem;
        }

        if (vong < 2) {
            cout << "\nSo thi sinh duoc di tiep: "
                 << dsDiTiep[vong + 1].size()
                 << endl;
        }
    }

    // --------------------------------------------------
    // Cap nhat tong diem chung cuoc
    // --------------------------------------------------

    bool capNhatTongDiem() {
        for (int i = 0; i < dsThiSinh.size(); i++) {
            string ma = dsThiSinh[i]->getMaThiSinh();

            // Mac dinh chua du dieu kien xep hang
            dsThiSinh[i]->setTongDiem(-1);

            // Chi xet thi sinh da vao chung ket
            if (dsDiTiep[2].count(ma) == 0)
                continue;

            // Phai co diem chung ket
            if (!dsVongThi[2]->daNhapDiem(ma))
                continue;

            double tong = 0;

            for (int j = 0; j < dsVongThi.size(); j++) {
                if (dsVongThi[j]->daNhapDiem(ma)) {
                    double diem =
                        dsVongThi[j]->tinhDiemThiSinh(
                            ma, cachTinh
                        );

                    if (diem < 0) {
                        cout << "Loi tinh diem cua thi sinh: "
                             << dsThiSinh[i]->getTenThiSinh()
                             << endl;
                        return false;
                    }

                    tong += diem;
                }
            }

            dsThiSinh[i]->setTongDiem(tong);
        }

        return true;
    }

    // --------------------------------------------------
    // Bang xep hang chung cuoc
    // --------------------------------------------------

    void bangXepHang() {
        if (dsThiSinh.empty()) {
            cout << "Chua co thi sinh!\n";
            return;
        }

        if (!capNhatTongDiem())
            return;

        vector<ThiSinh*> ds;

        for (int i = 0; i < dsThiSinh.size(); i++) {
            if (dsThiSinh[i]->getTongDiem() >= 0) {
                ds.push_back(dsThiSinh[i]);
            }
        }

        if (ds.empty()) {
            cout << "Chua co thi sinh du dieu kien "
                 << "xep hang chung cuoc!\n";
            return;
        }

        sort(
            ds.begin(),
            ds.end(),
            SoSanhThiSinhGiamDan()
        );

        cout << "\n========== BANG XEP HANG CHUNG CUOC ==========\n";

        cout << left << setw(8) << "Hang"
             << setw(15) << "Ma thi sinh"
             << setw(25) << "Ten thi sinh"
             << "Tong diem\n";

        int hang = 0;
        double diemTruoc = -1;

        for (int i = 0; i < ds.size(); i++) {
            double diem = ds[i]->getTongDiem();

            if (i == 0 ||
                fabs(diem - diemTruoc) > 0.000001) {
                hang = i + 1;
            }

            ds[i]->setXepHang(hang);

            cout << left << setw(8) << hang
                 << setw(15) << ds[i]->getMaThiSinh()
                 << setw(25) << ds[i]->getTenThiSinh()
                 << fixed << setprecision(2)
                 << diem << endl;

            diemTruoc = diem;
        }
    }

    // --------------------------------------------------
    // Xuat ket qua ra file
    // --------------------------------------------------

    void xuatKetQua() {
        if (dsThiSinh.empty()) {
            cout << "Chua co du lieu de xuat!\n";
            return;
        }

        if (!capNhatTongDiem())
            return;

        vector<ThiSinh*> ds;

        for (int i = 0; i < dsThiSinh.size(); i++) {
            if (dsThiSinh[i]->getTongDiem() >= 0) {
                ds.push_back(dsThiSinh[i]);
            }
        }

        if (ds.empty()) {
            cout << "Chua co thi sinh du dieu kien "
                 << "xuat ket qua!\n";
            return;
        }

        sort(
            ds.begin(),
            ds.end(),
            SoSanhThiSinhGiamDan()
        );

        ofstream file("KetQuaCuocThi.txt");

        if (!file.is_open()) {
            cout << "Khong the tao file!\n";
            return;
        }

        int hang = 0;
        double diemTruoc = -1;

        file << "========== KET QUA CUOC THI ==========\n";

        for (int i = 0; i < ds.size(); i++) {
            double diem = ds[i]->getTongDiem();

            if (i == 0 ||
                fabs(diem - diemTruoc) > 0.000001) {
                hang = i + 1;
            }

            file << "Hang: " << hang
                 << " | Ma: " << ds[i]->getMaThiSinh()
                 << " | Ten: " << ds[i]->getTenThiSinh()
                 << " | Tong diem: "
                 << fixed << setprecision(2)
                 << diem << endl;

            diemTruoc = diem;
        }

        file.close();

        cout << "Da xuat ket qua vao file KetQuaCuocThi.txt\n";
    }
};

// ==================================================
// PHAN 6: MENU VA HAM MAIN
// ==================================================

void hienThiMenu() {
    cout << "\n========================================\n";
    cout << "          QUAN LY CUOC THI\n";
    cout << "========================================\n";
    cout << "1. Dang ky thi sinh\n";
    cout << "2. Nhap diem giam khao\n";
    cout << "3. Chon cach tinh diem\n";
    cout << "4. Xac dinh thi sinh di tiep\n";
    cout << "5. Bang xep hang chung cuoc\n";
    cout << "6. Xuat ket qua ra file\n";
    cout << "7. Cai dat dieu kien qua vong\n";
    cout << "0. Thoat\n";
    cout << "========================================\n";
}

int main() {
    GiaiThi giaiThi;

    int chon;

    do {
        hienThiMenu();

        chon = nhapSo(
            "Nhap lua chon: ", 0, 7
        );

        switch (chon) {
            case 1:
                giaiThi.dangKyThiSinh();
                break;

            case 2:
                giaiThi.nhapDiemGiamKhao();
                break;

            case 3:
                giaiThi.chonCachTinhDiem();
                break;

            case 4:
                giaiThi.xacDinhThiSinhDiTiep();
                break;

            case 5:
                giaiThi.bangXepHang();
                break;

            case 6:
                giaiThi.xuatKetQua();
                break;

            case 7:
                giaiThi.caiDatDieuKienVongThi();
                break;

            case 0:
                cout << "Da thoat chuong trinh!\n";
                break;
        }

    } while (chon != 0);

    return 0;
}

