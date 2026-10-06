#include <iostream>
#include <string>

using namespace std;

class CanHo {
public:
    string maCanHo;
    string toaNha;
    int tang;
    float dienTich;
    int soPhongNgu;
    long long giaBan;
    string trangThai;

    CanHo() {
        maCanHo = "";
        toaNha = "";
        tang = 0;
        dienTich = 0;
        soPhongNgu = 0;
        giaBan = 0;
        trangThai = "";
    }

    CanHo(string ma, string toa, int tang,
           float dienTich, int phongNgu,
           long long gia, string trangThai) {

        maCanHo = ma;
        toaNha = toa;
        this->tang = tang;
        this->dienTich = dienTich;
        soPhongNgu = phongNgu;
        giaBan = gia;
        this->trangThai = trangThai;
    }
};


class QuanLyCanHo {
private:
    CanHo danhSachCanHo[200];
    int soLuongCanHo;

public:
    QuanLyCanHo() {
        soLuongCanHo = 0;
    }

    void nhapDanhSachCanHo();
    void inDanhSachCanHo();
    void sapXepTheoDienTich();
    void timKiemCanHoTheoMa(string ma);
    void timKiemCanHoTheoTrangThai(string trangThai);
    void boSungCanHo(CanHo canHo, int viTri);
    void xoaCanHo(int viTri);
};


// Nhap danh sach can ho
void QuanLyCanHo::nhapDanhSachCanHo() {

    cout << "Nhap so luong can ho: ";
    cin >> soLuongCanHo;

    for (int i = 0; i < soLuongCanHo; i++) {

        string ma, toa, trangThai;
        int tang, phongNgu;
        float dienTich;
        long long gia;

        cout << "\nNhap thong tin cho can ho thu "
             << i + 1 << ":" << endl;

        cout << "Ma can ho: ";
        cin >> ma;

        cout << "Toa nha: ";
        cin >> toa;

        cout << "Tang: ";
        cin >> tang;

        cout << "Dien tich: ";
        cin >> dienTich;

        cout << "So phong ngu: ";
        cin >> phongNgu;

        cout << "Gia ban: ";
        cin >> gia;

        cout << "Trang thai (ConBan/DaBan): ";
        cin >> trangThai;

        danhSachCanHo[i] =
            CanHo(ma, toa, tang, dienTich,
                  phongNgu, gia, trangThai);
    }
}


// In danh sach can ho
void QuanLyCanHo::inDanhSachCanHo() {

    if (soLuongCanHo == 0) {
        cout << "Danh sach can ho rong." << endl;
        return;
    }

    cout << "\nDanh sach can ho:" << endl;

    for (int i = 0; i < soLuongCanHo; i++) {

        cout << "Ma can ho: "
             << danhSachCanHo[i].maCanHo << endl;

        cout << "Toa nha: "
             << danhSachCanHo[i].toaNha << endl;

        cout << "Tang: "
             << danhSachCanHo[i].tang << endl;

        cout << "Dien tich: "
             << danhSachCanHo[i].dienTich
             << " m2" << endl;

        cout << "So phong ngu: "
             << danhSachCanHo[i].soPhongNgu << endl;

        cout << "Gia ban: "
             << danhSachCanHo[i].giaBan
             << " VND" << endl;

        cout << "Trang thai: "
             << danhSachCanHo[i].trangThai << endl;

        cout << "--------------------------" << endl;
    }
}


// Sap xep theo dien tich tang dan
void QuanLyCanHo::sapXepTheoDienTich() {

    if (soLuongCanHo == 0) {
        cout << "Danh sach can ho rong. "
             << "Khong the sap xep." << endl;
        return;
    }

    for (int i = 0; i < soLuongCanHo - 1; i++) {

        for (int j = i + 1; j < soLuongCanHo; j++) {

            if (danhSachCanHo[i].dienTich >
                danhSachCanHo[j].dienTich) {

                CanHo temp;

                temp = danhSachCanHo[i];

                danhSachCanHo[i] =
                    danhSachCanHo[j];

                danhSachCanHo[j] = temp;
            }
        }
    }

    cout << "\nDanh sach can ho sau khi "
         << "sap xep theo dien tich tang dan:"
         << endl;

    inDanhSachCanHo();
}


// Tim kiem theo ma can ho
void QuanLyCanHo::timKiemCanHoTheoMa(string ma) {

    int timThay = 0;

    for (int i = 0; i < soLuongCanHo; i++) {

        if (danhSachCanHo[i].maCanHo == ma) {

            cout << "\nTim thay can ho tai vi tri "
                 << i + 1 << ":" << endl;

            cout << "Ma can ho: "
                 << danhSachCanHo[i].maCanHo << endl;

            cout << "Toa nha: "
                 << danhSachCanHo[i].toaNha << endl;

            cout << "Tang: "
                 << danhSachCanHo[i].tang << endl;

            cout << "Dien tich: "
                 << danhSachCanHo[i].dienTich
                 << " m2" << endl;

            cout << "So phong ngu: "
                 << danhSachCanHo[i].soPhongNgu << endl;

            cout << "Gia ban: "
                 << danhSachCanHo[i].giaBan
                 << " VND" << endl;

            cout << "Trang thai: "
                 << danhSachCanHo[i].trangThai << endl;

            cout << "--------------------------" << endl;

            timThay = 1;
        }
    }

    if (timThay == 0) {
        cout << "Khong tim thay can ho co ma "
             << ma << "." << endl;
    }
}


// Tim kiem theo trang thai
void QuanLyCanHo::timKiemCanHoTheoTrangThai(
    string trangThai) {

    int timThay = 0;

    for (int i = 0; i < soLuongCanHo; i++) {

        if (danhSachCanHo[i].trangThai ==
            trangThai) {

            cout << "\nTim thay can ho tai vi tri "
                 << i + 1 << ":" << endl;

            cout << "Ma can ho: "
                 << danhSachCanHo[i].maCanHo << endl;

            cout << "Toa nha: "
                 << danhSachCanHo[i].toaNha << endl;

            cout << "Tang: "
                 << danhSachCanHo[i].tang << endl;

            cout << "Dien tich: "
                 << danhSachCanHo[i].dienTich
                 << " m2" << endl;

            cout << "So phong ngu: "
                 << danhSachCanHo[i].soPhongNgu << endl;

            cout << "Gia ban: "
                 << danhSachCanHo[i].giaBan
                 << " VND" << endl;

            cout << "Trang thai: "
                 << danhSachCanHo[i].trangThai << endl;

            cout << "--------------------------" << endl;

            timThay = 1;
        }
    }

    if (timThay == 0) {
        cout << "Khong tim thay can ho co "
             << "trang thai " << trangThai << "."
             << endl;
    }
}


// Bo sung can ho
void QuanLyCanHo::boSungCanHo(
    CanHo canHo, int viTri) {

    if (viTri >= soLuongCanHo) {
        viTri = soLuongCanHo;
    }

    if (soLuongCanHo >= 200 ||
        viTri < 0) {

        cout << "Khong the bo sung can ho "
             << "tai vi tri " << viTri << "."
             << endl;

        return;
    }

    for (int i = soLuongCanHo;
         i > viTri; i--) {

        danhSachCanHo[i] =
            danhSachCanHo[i - 1];
    }

    danhSachCanHo[viTri] = canHo;

    soLuongCanHo++;

    cout << "Da bo sung can ho tai vi tri "
         << viTri << "." << endl;
}


// Xoa can ho
void QuanLyCanHo::xoaCanHo(int viTri) {

    if (viTri < 0 ||
        viTri >= soLuongCanHo) {

        cout << "Khong the xoa can ho "
             << "tai vi tri " << viTri << "."
             << endl;

        return;
    }

    for (int i = viTri;
         i < soLuongCanHo - 1; i++) {

        danhSachCanHo[i] =
            danhSachCanHo[i + 1];
    }

    soLuongCanHo--;

    cout << "Da xoa can ho tai vi tri "
         << viTri << "." << endl;
}


int main() {

    QuanLyCanHo quanLy;

    int luaChon;

    do {

        cout << "\nMenu:" << endl;

        cout << "1. Nhap danh sach can ho" << endl;
        cout << "2. In danh sach can ho" << endl;
        cout << "3. Sap xep theo dien tich" << endl;
        cout << "4. Tim kiem can ho theo ma" << endl;
        cout << "5. Tim kiem can ho theo trang thai"
             << endl;
        cout << "6. Bo sung can ho" << endl;
        cout << "7. Xoa can ho" << endl;
        cout << "0. Thoat" << endl;

        cout << "Nhap lua chon: ";
        cin >> luaChon;


        switch (luaChon) {

            case 1: {

                quanLy.nhapDanhSachCanHo();

                break;
            }


            case 2: {

                quanLy.inDanhSachCanHo();

                break;
            }


            case 3: {

                quanLy.sapXepTheoDienTich();

                break;
            }


            case 4: {

                string ma;

                cout << "Nhap ma can ho can tim: ";
                cin >> ma;

                quanLy.timKiemCanHoTheoMa(ma);

                break;
            }


            case 5: {

                string trangThai;

                cout << "Nhap trang thai can tim "
                     << "(ConBan/DaBan): ";

                cin >> trangThai;

                quanLy.timKiemCanHoTheoTrangThai(
                    trangThai);

                break;
            }


            case 6: {

                string ma, toa, trangThai;

                int tang, phongNgu, viTri;

                float dienTich;

                long long gia;


                cout << "\nNhap thong tin can ho "
                     << "can bo sung:" << endl;

                cout << "Ma can ho: ";
                cin >> ma;

                cout << "Toa nha: ";
                cin >> toa;

                cout << "Tang: ";
                cin >> tang;

                cout << "Dien tich: ";
                cin >> dienTich;

                cout << "So phong ngu: ";
                cin >> phongNgu;

                cout << "Gia ban: ";
                cin >> gia;

                cout << "Trang thai (ConBan/DaBan): ";
                cin >> trangThai;

                cout << "Nhap vi tri can bo sung: ";
                cin >> viTri;

                quanLy.boSungCanHo(
                    CanHo(ma, toa, tang,
                          dienTich, phongNgu,
                          gia, trangThai),
                    viTri);

                break;
            }


            case 7: {

                int viTriXoa;

                cout << "Nhap vi tri can xoa: ";
                cin >> viTriXoa;

                quanLy.xoaCanHo(viTriXoa);

                break;
            }


            case 0: {

                cout << "Ket thuc chuong trinh."
                     << endl;

                break;
            }


            default: {

                cout << "Lua chon khong hop le. "
                     << "Vui long chon lai."
                     << endl;

                break;
            }
        }

    } while (luaChon != 0);


    return 0;
}

