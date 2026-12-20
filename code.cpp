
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









