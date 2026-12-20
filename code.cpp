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









