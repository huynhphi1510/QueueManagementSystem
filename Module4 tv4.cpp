#include <iostream>
#include <string>
#include <queue>
#include <vector>
#include <limits>
using namespace std;

// Cau truc thong tin khach hang
struct KhachHang {
    int soThuTu;
    string ten;
    string mucDich;
};

// Cau truc cua thu tuc
struct CuaThuTuc {
    int maCua;
    string tenCua;
    bool dangHoatDong;
    queue<KhachHang> hangDoi;
};

// MODULE 4 - CHUC NANG GOI KHACH
void goiKhach(vector<CuaThuTuc>& dsCua, int maCua) {
    // Tim cua theo ma cua
    for (size_t i = 0; i < dsCua.size(); i++) {
        if (dsCua[i].maCua == maCua) {
            if (!dsCua[i].dangHoatDong) {
                cout << "Cua dang tam ngung hoat dong!\n";
                return;
            }

            if (dsCua[i].hangDoi.empty()) {
                cout << "Hien tai cua chua co khach cho.\n";
                return;
            }

            // Lay khach dau tien ra khoi hang doi
            KhachHang kh = dsCua[i].hangDoi.front();
            dsCua[i].hangDoi.pop();

            cout << "\n========== GOI KHACH ==========\n";
            cout << "Cua: " << dsCua[i].tenCua << '\n';
            cout << "Moi khach co so thu tu: " << kh.soThuTu << '\n';
            cout << "Ho ten: " << kh.ten << '\n';
            cout << "Muc dich: " << kh.mucDich << '\n';
            cout << "Vui long den " << dsCua[i].tenCua
                 << " de duoc phuc vu.\n";
            return;
        }
    }

    cout << "Khong tim thay cua co ma " << maCua << ".\n";
}

// MODULE 4 - HIEN THI MAN HINH CHO
void hienThiManHinhCho(const vector<CuaThuTuc>& dsCua) {
    cout << "\n========== MAN HINH CHO ==========\n";

    for (const CuaThuTuc& cua : dsCua) {
        cout << "\n" << cua.tenCua << " (Ma cua: "
             << cua.maCua << ")\n";

        if (!cua.dangHoatDong) {
            cout << "Cua tam ngung hoat dong.\n";
            continue;
        }

        if (cua.hangDoi.empty()) {
            cout << "Khong co khach dang cho.\n";
            continue;
        }

        // Sao chep hang doi de duyet, khong lam mat du lieu goc
        queue<KhachHang> tam = cua.hangDoi;

        cout << "Cac so thu tu sap duoc goi: ";
        while (!tam.empty()) {
            cout << tam.front().soThuTu;
            tam.pop();

            if (!tam.empty()) cout << " -> ";
        }
        cout << '\n';
    }
}

// Du lieu mau de chay thu Module 4.
// Khi ghep voi bai cua nhom, thay phan du lieu mau bang du lieu
// va cau truc hang doi do cac thanh vien 1, 2, 3 cung cap.
int main() {
    vector<CuaThuTuc> dsCua;

    CuaThuTuc cua1;
    cua1.maCua = 1;
    cua1.tenCua = "Quay giao dich 1";
    cua1.dangHoatDong = true;
    cua1.hangDoi.push({101, "Nguyen Van An", "Giao dich"});
    cua1.hangDoi.push({102, "Tran Thi Binh", "Giao dich"});

    CuaThuTuc cua2;
    cua2.maCua = 2;
    cua2.tenCua = "Phong kham 2";
    cua2.dangHoatDong = true;
    cua2.hangDoi.push({103, "Le Van Cuong", "Kham benh"});
    cua2.hangDoi.push({104, "Pham Thi Dung", "Kham benh"});

    dsCua.push_back(cua1);
    dsCua.push_back(cua2);

    int luaChon;
    do {
        cout << "\n===== MODULE 4 - GOI KHACH =====\n";
        cout << "1. Goi khach tai cua\n";
        cout << "2. Hien thi man hinh cho\n";
        cout << "0. Thoat\n";
        cout << "Nhap lua chon: ";

        if (!(cin >> luaChon)) {
            cout << "Du lieu khong hop le!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (luaChon == 1) {
            int maCua;
            cout << "Nhap ma cua can goi: ";
            if (!(cin >> maCua)) {
                cout << "Ma cua khong hop le!\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            goiKhach(dsCua, maCua);
        }
        else if (luaChon == 2) {
            hienThiManHinhCho(dsCua);
        }
        else if (luaChon != 0) {
            cout << "Lua chon khong ton tai!\n";
        }

    } while (luaChon != 0);

    cout << "Da thoat chuong trinh.\n";
    return 0;
}
