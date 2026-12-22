xin chao
#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <map>
#include <set>
#include <algorithm>
#include <iomanip>
#include <fstream>
#include <cmath>
#include <stdexcept>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

// ==================== MAU CHU ====================

void mauDo() {
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 12);
#else
    cout << "\033[31m";
#endif
}

void mauXanh() {
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 10);
#else
    cout << "\033[32m";
#endif
}

void mauMacDinh() {
#ifdef _WIN32
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), 7);
#else
    cout << "\033[0m";
#endif
}

void thongBaoLoi(const string &s) {
    mauDo();
    cout << s;
    mauMacDinh();
}

void thongBaoThanhCong(const string &s) {
    mauXanh();
    cout << s;
    mauMacDinh();
}

void tieuDe(const string &s) {
    cout << "\n===== " << s << " =====\n";
}

// ==================== NHAP DU LIEU ====================

string nhapChuoi(const string &thongBao) {
    string s;

    while (true) {
        cout << thongBao;

        if (!getline(cin, s))
            throw runtime_error("Da ket thuc nhap lieu.");

        if (!s.empty())
            return s;

        thongBaoLoi("Khong duoc de trong!\n");
    }
}

int nhapSoNguyen(const string &thongBao,
                 int minValue, int maxValue) {
    string s;
    int n;
    char c;

    while (true) {
        cout << thongBao;

        if (!getline(cin, s))
            throw runtime_error("Da ket thuc nhap lieu.");

        stringstream ss(s);

        if (ss >> n && !(ss >> c) &&
            n >= minValue && n <= maxValue)
            return n;

        thongBaoLoi("Du lieu khong hop le! Nhap lai.\n");
    }
}

double nhapSoThuc(const string &thongBao,
                  double minValue, double maxValue) {
    string s;
    double x;
    char c;

    while (true) {
        cout << thongBao;

        if (!getline(cin, s))
            throw runtime_error("Da ket thuc nhap lieu.");

        stringstream ss(s);

        if (ss >> x && !(ss >> c) &&
            x == x &&
            x >= minValue && x <= maxValue)
            return x;

        thongBaoLoi("Du lieu khong hop le! Nhap lai.\n");
    }
}

// ==================== LOP THI SINH ====================

class ThiSinh {
protected:
    string maThiSinh;
    string tenThiSinh;
    double tongDiem;
    int xepHang;

public:
    ThiSinh() {
        tongDiem = 0;
        xepHang = 0;
    }

    virtual ~ThiSinh() {}

    virtual void nhap() {
        maThiSinh = nhapChuoi("Nhap ma thi sinh: ");
        tenThiSinh = nhapChuoi("Nhap ten thi sinh: ");
    }

    virtual void xuat() const {
        cout << left
             << setw(12) << maThiSinh
             << setw(25) << tenThiSinh
             << setw(12) << fixed << setprecision(2)
             << tongDiem
             << xepHang << endl;
    }

    string getMaThiSinh() const {
        return maThiSinh;
    }

    string getTenThiSinh() const {
        return tenThiSinh;
    }

    double getTongDiem() const {
        return tongDiem;
    }

    void setTongDiem(double d) {
        tongDiem = d;
    }

    void setXepHang(int h) {
        xepHang = h;
    }

    bool operator>(const ThiSinh &other) const {
        return tongDiem > other.tongDiem;
    }

    bool operator==(const ThiSinh &other) const {
        return fabs(tongDiem - other.tongDiem) < 0.000001;
    }

    bool operator<(const ThiSinh &other) const {
        if (fabs(tongDiem - other.tongDiem) > 0.000001)
            return tongDiem > other.tongDiem;

        return maThiSinh < other.maThiSinh;
    }
};

// ==================== THI SINH CA NHAN ====================

class ThiSinhCaNhan : public ThiSinh {
private:
    string ngaySinh;
    string truong;

public:
    virtual void nhap() {
        ThiSinh::nhap();

        ngaySinh = nhapChuoi("Nhap ngay sinh: ");
        truong = nhapChuoi("Nhap truong: ");
    }

    virtual void xuat() const {
        ThiSinh::xuat();

        cout << "   Ngay sinh: " << ngaySinh
             << " | Truong: " << truong << endl;
    }
};

// ==================== THI SINH DOI ====================

class ThiSinhDoi : public ThiSinhCaNhan {
private:
    vector<string> thanhVien;

public:
    virtual void nhap() {
        ThiSinh::nhap();

        int n = nhapSoNguyen(
            "Nhap so thanh vien trong doi (1-20): ",
            1, 20
        );

        thanhVien.clear();

        int i;

        for (i = 0; i < n; ++i) {
            cout << "Thanh vien " << i + 1 << endl;

            thanhVien.push_back(
                nhapChuoi("Nhap ho ten: ")
            );
        }
    }

    virtual void xuat() const {
        ThiSinh::xuat();

        cout << "   Thanh vien: ";

        int i;

        for (i = 0; i < (int)thanhVien.size(); ++i) {
            if (i > 0)
                cout << ", ";

            cout << thanhVien[i];
        }

        cout << endl;
    }
};

// ==================== LOP GIAM KHAO ====================

class GiamKhao {
private:
    string ten;
    double diem;
    double trongSo;

public:
    GiamKhao(const string &t, double d, double w) {
        ten = t;
        diem = d;
        trongSo = w;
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

// ==================== STRATEGY TINH DIEM ====================

class CachTinhDiem {
public:
    virtual ~CachTinhDiem() {}

    virtual double tinhDiem(
        const vector<GiamKhao> &ds
    ) const = 0;

    virtual string getTenCachTinh() const = 0;
};

class TongDiem : public CachTinhDiem {
public:
    virtual double tinhDiem(
        const vector<GiamKhao> &ds
    ) const {
        double tong = 0;

        int i;

        for (i = 0; i < (int)ds.size(); ++i)
            tong += ds[i].getDiem();

        return tong;
    }

    virtual string getTenCachTinh() const {
        return "Tong diem";
    }
};

class BoCaoThap : public CachTinhDiem {
public:
    virtual double tinhDiem(
        const vector<GiamKhao> &ds
    ) const {
        if (ds.size() < 3)
            return -1;

        double tong = 0;
        double cao = ds[0].getDiem();
        double thap = ds[0].getDiem();

        int i;

        for (i = 0; i < (int)ds.size(); ++i) {
            double d = ds[i].getDiem();

            tong += d;

            if (d > cao)
                cao = d;

            if (d < thap)
                thap = d;
        }

        return (tong - cao - thap) /
               (double)(ds.size() - 2);
    }

    virtual string getTenCachTinh() const {
        return "Bo diem cao nhat va thap nhat";
    }
};

class TrungBinhTrongSo : public CachTinhDiem {
public:
    virtual double tinhDiem(
        const vector<GiamKhao> &ds
    ) const {
        double tongDiem = 0;
        double tongTrongSo = 0;

        int i;

        for (i = 0; i < (int)ds.size(); ++i) {
            tongDiem += ds[i].getDiem()
                        * ds[i].getTrongSo();

            tongTrongSo += ds[i].getTrongSo();
        }

        if (tongTrongSo <= 0)
            return -1;

        return tongDiem / tongTrongSo;
    }

    virtual string getTenCachTinh() const {
        return "Trung binh co trong so";
    }
};

// ==================== LOP VONG THI ====================

class VongThi {
protected:
    string tenVong;
    map<string, vector<GiamKhao> > bangDiem;

public:
    VongThi(const string &ten) {
        tenVong = ten;
    }

    virtual ~VongThi() {}

    string getTenVong() const {
        return tenVong;
    }

    void nhapDiem(
        const string &ma,
        const vector<GiamKhao> &ds
    ) {
        bangDiem[ma] = ds;
    }

    bool daNhapDiem(const string &ma) const {
        return bangDiem.find(ma) != bangDiem.end();
    }

    double chamDiem(
        const string &ma,
        const CachTinhDiem &cach
    ) const {
        map<string, vector<GiamKhao> >::const_iterator it;

        it = bangDiem.find(ma);

        if (it == bangDiem.end())
            return -1;

        return chamDiem(it->second, cach);
    }

    virtual double chamDiem(
        const vector<GiamKhao> &ds,
        const CachTinhDiem &cach
    ) const = 0;

    virtual bool dieuKienDi(
        double diem,
        int hang
    ) const = 0;

    virtual void caiDatDieuKien() = 0;
};

class VongTracNghiem : public VongThi {
protected:
    double nguongDiem;

public:
    VongTracNghiem()
        : VongThi("Vong trac nghiem") {
        nguongDiem = 70;
    }

    virtual double chamDiem(
        const vector<GiamKhao> &ds,
        const CachTinhDiem &cach
    ) const {
        return cach.tinhDiem(ds);
    }

    virtual bool dieuKienDi(
        double diem,
        int
    ) const {
        return diem >= nguongDiem;
    }

    virtual void caiDatDieuKien() {
        nguongDiem = nhapSoThuc(
            "Nhap nguong diem qua vong (0-100): ",
            0, 100
        );
    }
};

class VongThucHanh : public VongTracNghiem {
protected:
    int soLuongTop;

public:
    VongThucHanh()
        : VongTracNghiem() {
        tenVong = "Vong thuc hanh";
        soLuongTop = 10;
    }

    virtual bool dieuKienDi(
        double,
        int hang
    ) const {
        return hang > 0 && hang <= soLuongTop;
    }

    virtual void caiDatDieuKien() {
        soLuongTop = nhapSoNguyen(
            "Nhap so thi sinh top duoc di tiep (1-100): ",
            1, 100
        );
    }
};

class VongChungKet : public VongThucHanh {
public:
    VongChungKet()
        : VongThucHanh() {
        tenVong = "Vong chung ket";
        nguongDiem = 70;
    }

    virtual bool dieuKienDi(
        double diem,
        int
    ) const {
        return diem >= nguongDiem;
    }

    virtual void caiDatDieuKien() {
        nguongDiem = nhapSoThuc(
            "Nhap nguong diem dat chung ket (0-100): ",
            0, 100
        );
    }
};

// ==================== FACTORY ====================

class VongThiFactory {
public:
    static VongThi *taoVongThi(int loai) {
        if (loai == 1)
            return new VongTracNghiem();

        if (loai == 2)
            return new VongThucHanh();

        if (loai == 3)
            return new VongChungKet();

        return NULL;
    }
};

// ==================== KET QUA VONG ====================

struct KetQuaVong {
    ThiSinh *thiSinh;
    double diem;

    KetQuaVong(ThiSinh *ts = NULL, double d = 0) {
        thiSinh = ts;
        diem = d;
    }
};

struct SoSanhDiemGiamDan {
    bool operator()(
        const KetQuaVong &a,
        const KetQuaVong &b
    ) const {
        if (fabs(a.diem - b.diem) > 0.000001)
            return a.diem > b.diem;

        return a.thiSinh->getMaThiSinh()
               < b.thiSinh->getMaThiSinh();
    }
};

bool soSanhThiSinh(ThiSinh *a, ThiSinh *b) {
    return *a < *b;
}

// ==================== QUAN LY CUOC THI ====================

class GiaiThi {
private:
    vector<ThiSinh*> dsThiSinh;
    vector<VongThi*> dsVongThi;

    CachTinhDiem *cachTinh;

    vector< set<string> > dsDiTiep;
    vector< map<string, double> > diemVong;

    bool daXetVong[3];

    ThiSinh *timThiSinh(const string &ma) const {
        int i;

        for (i = 0; i < (int)dsThiSinh.size(); ++i) {
            if (dsThiSinh[i]->getMaThiSinh() == ma)
                return dsThiSinh[i];
        }

        return NULL;
    }

    vector<ThiSinh*> danhSachThamGia(int vong) const {
        vector<ThiSinh*> ds;

        int i;

        for (i = 0; i < (int)dsThiSinh.size(); ++i) {
            string ma = dsThiSinh[i]->getMaThiSinh();

            if (vong == 0 || dsDiTiep[vong - 1].count(ma))
                ds.push_back(dsThiSinh[i]);
        }

        return ds;
    }

    void xoaKetQuaTuVong(int vong) {
        int i;

        for (i = vong; i < 3; ++i) {
            diemVong[i].clear();
            dsDiTiep[i].clear();
            daXetVong[i] = false;
        }

        capNhatTongDiem();
    }

    void capNhatTongDiem() {
        int i;

        for (i = 0; i < (int)dsThiSinh.size(); ++i) {
            string ma = dsThiSinh[i]->getMaThiSinh();

            double tong = 0;

            int j;

            bool duChungKet =
                dsDiTiep[2].count(ma) > 0 &&
                diemVong[2].find(ma) != diemVong[2].end();

            if (duChungKet) {
                for (j = 0; j < 3; ++j) {
                    map<string, double>::const_iterator it;

                    it = diemVong[j].find(ma);

                    if (it != diemVong[j].end())
                        tong += it->second;
                }

                dsThiSinh[i]->setTongDiem(tong);
            } else {
                dsThiSinh[i]->setTongDiem(-1);
            }
        }
    }

public:
    GiaiThi() {
        cachTinh = new TongDiem();

        dsVongThi.push_back(VongThiFactory::taoVongThi(1));
        dsVongThi.push_back(VongThiFactory::taoVongThi(2));
        dsVongThi.push_back(VongThiFactory::taoVongThi(3));

        dsDiTiep.resize(3);
        diemVong.resize(3);

        daXetVong[0] = false;
        daXetVong[1] = false;
        daXetVong[2] = false;
    }

    ~GiaiThi() {
        int i;

        for (i = 0; i < (int)dsThiSinh.size(); ++i)
            delete dsThiSinh[i];

        for (i = 0; i < (int)dsVongThi.size(); ++i)
            delete dsVongThi[i];

        delete cachTinh;
    }

    // DANG KY THI SINH

    void dangKyThiSinh() {
        tieuDe("DANG KY THI SINH");

        cout << "1. Thi sinh ca nhan\n";
        cout << "2. Thi sinh doi\n";

        int loai = nhapSoNguyen(
            "Chon loai thi sinh: ", 1, 2
        );

        ThiSinh *ts;

        if (loai == 1)
            ts = new ThiSinhCaNhan();
        else
            ts = new ThiSinhDoi();

        ts->nhap();

        if (timThiSinh(ts->getMaThiSinh()) != NULL) {
            thongBaoLoi("Ma thi sinh/doi da ton tai!\n");
            delete ts;
            return;
        }

        dsThiSinh.push_back(ts);

        thongBaoThanhCong("Dang ky thanh cong!\n");
    }

    // IN DANH SACH THI SINH

    void inDanhSachThiSinh() const {
        if (dsThiSinh.empty()) {
            cout << "Chua co thi sinh!\n";
            return;
        }

        cout << "\n========== DANH SACH THI SINH ==========\n";

        cout << left
             << setw(12) << "Ma"
             << setw(25) << "Ten"
             << setw(12) << "Tong diem"
             << "Hang" << endl;

        int i;

        for (i = 0; i < (int)dsThiSinh.size(); ++i)
            dsThiSinh[i]->xuat();
    }

    // CHON CACH TINH DIEM

    void chonCachTinhDiem() {
        tieuDe("CHON CACH TINH DIEM");

        cout << "1. Tong diem\n";
        cout << "2. Bo diem cao nhat va thap nhat\n";
        cout << "3. Trung binh co trong so\n";

        int chon = nhapSoNguyen(
            "Chon cach tinh: ", 1, 3
        );

        CachTinhDiem *moi = NULL;

        if (chon == 1)
            moi = new TongDiem();
        else if (chon == 2)
            moi = new BoCaoThap();
        else
            moi = new TrungBinhTrongSo();

        delete cachTinh;
        cachTinh = moi;

        xoaKetQuaTuVong(0);

        cout << "Da chon: "
             << cachTinh->getTenCachTinh()
             << ". Hay xet lai ket qua cac vong.\n";
    }

    // CAI DAT DIEU KIEN QUA VONG

    void caiDatDieuKienVongThi() {
        tieuDe("CAI DAT DIEU KIEN QUA VONG");

        cout << "1. Vong trac nghiem\n";
        cout << "2. Vong thuc hanh\n";
        cout << "3. Vong chung ket\n";

        int v = nhapSoNguyen(
            "Chon vong can cai dat: ", 1, 3
        ) - 1;

        dsVongThi[v]->caiDatDieuKien();

        xoaKetQuaTuVong(v);

        cout << "Da cap nhat dieu kien.\n";
    }

    // NHAP DIEM GIAM KHAO

    void nhapDiemGiamKhao() {
        tieuDe("NHAP DIEM GIAM KHAO");

        if (dsThiSinh.empty()) {
            cout << "Chua co thi sinh!\n";
            return;
        }

        cout << "1. Vong trac nghiem\n";
        cout << "2. Vong thuc hanh\n";
        cout << "3. Vong chung ket\n";

        int v = nhapSoNguyen(
            "Chon vong thi: ", 1, 3
        ) - 1;

        if (v > 0 && !daXetVong[v - 1]) {
            thongBaoLoi(
                "Can xet ket qua vong truoc truoc khi nhap diem!\n"
            );
            return;
        }

        vector<ThiSinh*> ds = danhSachThamGia(v);

        if (ds.empty()) {
            cout << "Khong co thi sinh duoc tham gia vong nay!\n";
            return;
        }

        cout << "\nDANH SACH THI SINH THAM GIA\n";

        int i;

        for (i = 0; i < (int)ds.size(); ++i) {
            cout << i + 1 << ". "
                 << ds[i]->getMaThiSinh()
                 << " - "
                 << ds[i]->getTenThiSinh()
                 << endl;
        }

        int stt = nhapSoNguyen(
            "Chon thi sinh: ", 1, (int)ds.size()
        ) - 1;

        ThiSinh *ts = ds[stt];

        if (dsVongThi[v]->daNhapDiem(ts->getMaThiSinh())) {
            int sua = nhapSoNguyen(
                "Thi sinh da co diem. Nhap lai? (1-Co, 0-Khong): ",
                0, 1
            );

            if (!sua)
                return;
        }

        int soGK = nhapSoNguyen(
            "Nhap so luong giam khao (1-20): ",
            1, 20
        );

        vector<GiamKhao> dsGK;

        for (i = 0; i < soGK; ++i) {
            cout << "\nGiam khao " << i + 1 << endl;

            string ten = nhapChuoi("Ten giam khao: ");

            double diem = nhapSoThuc(
                "Diem (0-100): ", 0, 100
            );

            double trongSo = nhapSoThuc(
                "Trong so (0.01-100): ", 0.01, 100
            );

            dsGK.push_back(
                GiamKhao(ten, diem, trongSo)
            );
        }

        dsVongThi[v]->nhapDiem(
            ts->getMaThiSinh(), dsGK
        );

        xoaKetQuaTuVong(v);

        thongBaoThanhCong("Nhap diem thanh cong!\n");
    }

    // XAC DINH THI SINH DI TIEP

    void xacDinhThiSinhDiTiep() {
        tieuDe("XAC DINH THI SINH DI TIEP");

        cout << "1. Vong trac nghiem\n";
        cout << "2. Vong thuc hanh\n";
        cout << "3. Vong chung ket\n";

        int v = nhapSoNguyen(
            "Chon vong can xet: ", 1, 3
        ) - 1;

        if (v > 0 && !daXetVong[v - 1]) {
            cout << "Can xet ket qua vong truoc truoc!\n";
            return;
        }

        vector<ThiSinh*> ds = danhSachThamGia(v);

        if (ds.empty()) {
            cout << "Khong co thi sinh tham gia!\n";
            return;
        }

        vector<KetQuaVong> kq;

        int i;

        for (i = 0; i < (int)ds.size(); ++i) {
            string ma = ds[i]->getMaThiSinh();

            if (!dsVongThi[v]->daNhapDiem(ma)) {
                cout << "Thieu diem cua thi sinh "
                     << ma
                     << ". Chua the xet vong.\n";
                return;
            }

            double d = dsVongThi[v]->chamDiem(
                ma, *cachTinh
            );

            if (d < 0) {
                cout << "Khong the tinh diem. "
                     << "Cach bo cao/thap can it nhat "
                     << "3 giam khao.\n";
                return;
            }

            kq.push_back(KetQuaVong(ds[i], d));
        }

        sort(
            kq.begin(),
            kq.end(),
            SoSanhDiemGiamDan()
        );

        if (v < 2) {
            dsDiTiep[v + 1].clear();
            diemVong[v + 1].clear();
            daXetVong[v + 1] = false;

            if (v == 0) {
                dsDiTiep[2].clear();
                diemVong[2].clear();
                daXetVong[2] = false;
            }
        }

        int hang = 0;
        double diemTruoc = -1;

        cout << "\n========== KET QUA "
             << dsVongThi[v]->getTenVong()
             << " ==========\n";

        for (i = 0; i < (int)kq.size(); ++i) {
            if (i == 0 ||
                fabs(kq[i].diem - diemTruoc) > 0.000001) {
                hang = i + 1;
            }

            string ma = kq[i].thiSinh->getMaThiSinh();

            diemVong[v][ma] = kq[i].diem;

            bool dat = dsVongThi[v]->dieuKienDi(
                kq[i].diem, hang
            );

            if (dat && v < 2)
                dsDiTiep[v + 1].insert(ma);

            cout << "Hang " << hang
                 << " | " << ma
                 << " | " << kq[i].thiSinh->getTenThiSinh()
                 << " | Diem: "
                 << fixed << setprecision(2)
                 << kq[i].diem;

            if (v < 2) {
                cout << (dat
                    ? " | DUOC DI TIEP"
                    : " | KHONG DUOC DI TIEP");
            } else {
                cout << (dat
                    ? " | DAT CHUAN"
                    : " | CHUA DAT CHUAN");
            }

            cout << endl;

            diemTruoc = kq[i].diem;
        }

        daXetVong[v] = true;

        if (v < 2) {
            cout << "So thi sinh duoc di tiep: "
                 << dsDiTiep[v + 1].size()
                 << endl;
        }

        capNhatTongDiem();
    }

    // BANG XEP HANG

    void bangXepHang() {
        tieuDe("BANG XEP HANG CHUNG CUOC");

        if (!daXetVong[2]) {
            cout << "Chua hoan tat xet ket qua chung ket!\n";
            return;
        }

        vector<ThiSinh*> ds;

        int i;

        for (i = 0; i < (int)dsThiSinh.size(); ++i) {
            if (dsThiSinh[i]->getTongDiem() >= 0)
                ds.push_back(dsThiSinh[i]);
        }

        if (ds.empty()) {
            cout << "Chua co thi sinh du dieu kien xep hang!\n";
            return;
        }

        sort(ds.begin(), ds.end(), soSanhThiSinh);

        cout << "\n================ BANG XEP HANG CHUNG CUOC ================\n";

        cout << left
             << setw(8) << "Hang"
             << setw(12) << "Ma TS"
             << setw(25) << "Ten thi sinh"
             << "Tong diem" << endl;

        for (i = 0; i < (int)ds.size(); ++i) {
            ds[i]->setXepHang(i + 1);

            cout << left
                 << setw(8) << i + 1
                 << setw(12) << ds[i]->getMaThiSinh()
                 << setw(25) << ds[i]->getTenThiSinh()
                 << fixed << setprecision(2)
                 << ds[i]->getTongDiem()
                 << endl;
        }

        cout << "Neu bang diem, ma thi sinh tang dan "
             << "duoc uu tien xep truoc.\n";
    }

    // XUAT KET QUA

    void xuatKetQua() {
        tieuDe("XUAT KET QUA RA FILE");

        if (!daXetVong[2]) {
            cout << "Chua co ket qua chung ket de xuat!\n";
            return;
        }

        vector<ThiSinh*> ds;

        int i;

        for (i = 0; i < (int)dsThiSinh.size(); ++i) {
            if (dsThiSinh[i]->getTongDiem() >= 0)
                ds.push_back(dsThiSinh[i]);
        }

        sort(ds.begin(), ds.end(), soSanhThiSinh);

        ofstream f("KetQuaCuocThi.txt");

        if (!f) {
            thongBaoLoi(
                "Khong tao duoc tep KetQuaCuocThi.txt!\n"
            );
            return;
        }

        f << "HANG | MA THI SINH | TEN THI SINH | TONG DIEM\n";

        for (i = 0; i < (int)ds.size(); ++i) {
            f << i + 1 << " | "
              << ds[i]->getMaThiSinh() << " | "
              << ds[i]->getTenThiSinh() << " | "
              << fixed << setprecision(2)
              << ds[i]->getTongDiem()
              << endl;
        }

        f.close();

        thongBaoThanhCong(
            "Da xuat ket qua vao tep KetQuaCuocThi.txt\n"
        );
    }

    // ==================== MENU ====================

    void menu() {
        int chon;

        do {
            cout << "\n========================================\n";
            cout << "             QUAN LY CUOC THI\n";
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

            chon = nhapSoNguyen(
                "Nhap lua chon: ", 0, 7
            );

            try {
                switch (chon) {
                    case 1:
                        dangKyThiSinh();
                        break;

                    case 2:
                        nhapDiemGiamKhao();
                        break;

                    case 3:
                        chonCachTinhDiem();
                        break;

                    case 4:
                        xacDinhThiSinhDiTiep();
                        break;

                    case 5:
                        bangXepHang();
                        break;

                    case 6:
                        xuatKetQua();
                        break;

                    case 7:
                        caiDatDieuKienVongThi();
                        break;

                    case 0:
                        cout << "Ket thuc chuong trinh!\n";
                        break;
                }
            } catch (const exception &e) {
                thongBaoLoi(
                    string("Loi: ") + e.what() + "\n"
                );
            }

        } while (chon != 0);
    }
};

// ==================== MAIN ====================

int main() {
    try {
        GiaiThi giaiThi;
        giaiThi.menu();
    }
    catch (const exception &e) {
        cout << "Chuong trinh ket thuc: "
             << e.what() << endl;
    }

    return 0;
}
