#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <ctime>
#include <cstdlib>

using namespace std;

// ============================================================================
// MODULE 1: CAU TRUC DU LIEU QUEUE & DOI TUONG KHACH HANG
// ============================================================================
struct KhachHang {
    int stt;
    string tenKhach;
    string sdt;
    string mucDich;
    string thoiGianLaySo;
};

struct Node {
    KhachHang data;
    Node* next;
};

struct Queue {
    Node* frontNode;
    Node* rearNode;
    int count;

    Queue() : frontNode(nullptr), rearNode(nullptr), count(0) {}
};

bool isEmpty(const Queue& q) {
    return q.frontNode == nullptr;
}

void push(Queue& q, KhachHang kh) {
    Node* newNode = new Node{kh, nullptr};
    if (isEmpty(q)) {
        q.frontNode = q.rearNode = newNode;
    } else {
        q.rearNode->next = newNode;
        q.rearNode = newNode;
    }
    q.count++;
}

bool pop(Queue& q, KhachHang& outKh) {
    if (isEmpty(q)) return false;
    Node* temp = q.frontNode;
    outKh = temp->data;
    q.frontNode = q.frontNode->next;
    if (q.frontNode == nullptr) {
        q.rearNode = nullptr;
    }
    delete temp;
    q.count--;
    return true;
}

bool front(const Queue& q, KhachHang& outKh) {
    if (isEmpty(q)) return false;
    outKh = q.frontNode->data;
    return true;
}

void destroyQueue(Queue& q) {
    KhachHang dummy;
    while (pop(q, dummy));
}

// ============================================================================
// MODULE 2: QUAN LY DANH SACH CUA THU TUC
// ============================================================================
struct Cuathutuc {
    string office_id;
    string counter_name;
    string status; // "Dang mo", "Tam dong", "Dang bao tri"
    Queue hangDoi;
};

inline bool compareByOfficeId(const Cuathutuc& a, const Cuathutuc& b) {
    return a.office_id < b.office_id;
}

int binarySearchByOfficeId(const vector<Cuathutuc>& dsCua, const string& targetId) {
    Cuathutuc temp;
    temp.office_id = targetId;
    auto it = lower_bound(dsCua.begin(), dsCua.end(), temp, compareByOfficeId);
    if (it != dsCua.end() && it->office_id == targetId) {
        return static_cast<int>(distance(dsCua.begin(), it));
    }
    return -1;
}

void khoiTaoCuaThuTuc(vector<Cuathutuc>& dsCua) {
    dsCua.clear();
    dsCua.push_back({"C01", "Tiep nhan ho so & Dang ky", "Dang mo", Queue()});
    dsCua.push_back({"C02", "Thu phi & Thanh toan", "Dang mo", Queue()});
    dsCua.push_back({"C03", "Tra ket qua & Tu van", "Tam dong", Queue()});
    dsCua.push_back({"C04", "Kham tong quat & Cap cuu", "Dang mo", Queue()});
    sort(dsCua.begin(), dsCua.end(), compareByOfficeId);
}

void hienThiDanhSachCua(const vector<Cuathutuc>& dsCua) {
    cout << "\n+--------+--------------------------------+---------------+----------+\n";
    cout << "| Ma Cua | Ten Quay / Phong Ban           | Trang Thai    | Dang Cho |\n";
    cout << "+--------+--------------------------------+---------------+----------+\n";
    for (const auto& cua : dsCua) {
        cout << "| " << left << setw(6) << cua.office_id
             << " | " << left << setw(30) << cua.counter_name
             << " | " << left << setw(13) << cua.status
             << " | " << right << setw(8) << cua.hangDoi.count << " |\n";
    }
    cout << "+--------+--------------------------------+---------------+----------+\n";
}

// ============================================================================
// HAM HO TRO XU LY NGOAI LE & NHAP LIEU (MODULE 5)
// ============================================================================
inline void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

int inputValidInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) {
                clearInputBuffer();
                return value;
            }
            cout << "  [Loi] Lua chon ngoai pham vi [" << minVal << " - " << maxVal << "]! Vui long nhap lai.\n";
        } else {
            cout << "  [Loi] Du lieu sai dinh dang! Vui long chi nhap so nguyen.\n";
            clearInputBuffer();
        }
    }
}

string inputNonEmptyString(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);
        input = trim(input);
        if (!input.empty()) return input;
        cout << "  [Loi] Du lieu khong duoc de trong! Vui long nhap lai.\n";
    }
}

bool isValidPhone(const string& phone) {
    if (phone.size() < 9 || phone.size() > 11) return false;
    for (char c : phone) {
        if (!isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}

string getCurrentTime() {
    time_t now = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%H:%M:%S %d/%m/%Y", localtime(&now));
    return string(buf);
}

// Bo sung chuc nang them cua moi tu MD2 (co kiem tra trung ma & giu thu tu)
void themCuaThuTucMoi(vector<Cuathutuc>& dsCua) {
    string id = inputNonEmptyString("Nhap Ma cua moi (VD: C05): ");
    Cuathutuc o;
    o.office_id = id;

    auto it = lower_bound(dsCua.begin(), dsCua.end(), o, compareByOfficeId);
    if (it != dsCua.end() && it->office_id == o.office_id) {
        cout << "  [Loi] Ma cua '" << id << "' da ton tai!\n";
        return;
    }

    o.counter_name = inputNonEmptyString("Nhap Ten quay / phong ban: ");
    cout << "Chon trang thai ban dau:\n  1. Dang mo\n  2. Tam dong\n";
    int st = inputValidInt("Lua chon (1-2): ", 1, 2);
    o.status = (st == 1) ? "Dang mo" : "Tam dong";

    dsCua.insert(it, std::move(o));
    cout << "  [Thanh cong] Da them cua thu tuc '" << id << "'!\n";
}

void capNhatTrangThaiCua(vector<Cuathutuc>& dsCua) {
    hienThiDanhSachCua(dsCua);
    string maCua = inputNonEmptyString("Nhap Ma cua can cap nhat trang thai: ");
    int idx = binarySearchByOfficeId(dsCua, maCua);

    if (idx == -1) {
        cout << "  [Loi] Khong tim thay ma cua '" << maCua << "'!\n";
        return;
    }

    cout << "Chon trang thai moi cho cua " << maCua << ":\n";
    cout << "  1. Dang mo\n  2. Tam dong\n  3. Dang bao tri\n";
    int st = inputValidInt("Lua chon (1-3): ", 1, 3);
    if (st == 1) dsCua[idx].status = "Dang mo";
    else if (st == 2) dsCua[idx].status = "Tam dong";
    else dsCua[idx].status = "Dang bao tri";

    cout << "  [Thanh cong] Da cap nhat trang thai cua " << maCua << " thanh '" << dsCua[idx].status << "'.\n";
}

// ============================================================================
// MODULE 3: NGHIEP VU KHACH HANG LAY SO
// ============================================================================
void inPhieuSoThuTu(const KhachHang& kh, const Cuathutuc& cua) {
    cout << "\n  +==========================================+\n";
    cout << "  |             PHIEU SO THU TU              |\n";
    cout << "  +==========================================+\n";
    cout << "    So thu tu   : " << setw(3) << setfill('0') << kh.stt << setfill(' ') << "\n";
    cout << "    Khach hang  : " << kh.tenKhach << "\n";
    cout << "    So DT       : " << kh.sdt << "\n";
    cout << "    Muc dich    : " << kh.mucDich << "\n";
    cout << "    Quay phuc vu: [" << cua.office_id << "] " << cua.counter_name << "\n";
    cout << "    Thoi gian   : " << kh.thoiGianLaySo << "\n";
    cout << "    Truoc ban   : " << (cua.hangDoi.count - 1) << " nguoi dang cho\n";
    cout << "  +==========================================+\n";
}

void khachHangLaySo(vector<Cuathutuc>& dsCua, int& sttTuDong) {
    cout << "\n--- NGHIEP VU: KHACH HANG LAY SO ---\n";
    hienThiDanhSachCua(dsCua);

    string ten = inputNonEmptyString("Nhap ho va ten khach hang: ");
    if (ten.size() > 50) ten = ten.substr(0, 50);

    string sdt;
    while (true) {
        sdt = inputNonEmptyString("Nhap so dien thoai (9-11 chu so): ");
        if (isValidPhone(sdt)) break;
        cout << "  [Loi] So dien thoai khong hop le! Vui long nhap lai.\n";
    }

    cout << "Chon muc dich giao dich (tuong ung voi cac cua):\n";
    for (size_t i = 0; i < dsCua.size(); ++i) {
        cout << "  " << (i + 1) << ". [" << dsCua[i].office_id << "] "
             << dsCua[i].counter_name << " (" << dsCua[i].status << ")\n";
    }

    int chon = inputValidInt("Chon dich vu (1-" + to_string(dsCua.size()) + "): ", 1, static_cast<int>(dsCua.size()));
    Cuathutuc& cuaDuocChon = dsCua[chon - 1];

    if (cuaDuocChon.status != "Dang mo") {
        cout << "  [Canh bao] Cua " << cuaDuocChon.office_id << " hien dang '"
             << cuaDuocChon.status << "', khong the cap so!\n";
        return;
    }

    sttTuDong = (sttTuDong % 999) + 1;
    KhachHang khMoi{sttTuDong, ten, sdt, cuaDuocChon.counter_name, getCurrentTime()};
    push(cuaDuocChon.hangDoi, khMoi);
    inPhieuSoThuTu(khMoi, cuaDuocChon);
}

// ============================================================================
// MODULE 4: NGHIEP VU GOI KHACH & HIEN THI MAN HINH CHO
// ============================================================================
void inDanhSachChoCuaQuay(const Queue& q) {
    if (isEmpty(q)) {
        cout << "[Trong]";
        return;
    }
    Node* curr = q.frontNode;
    while (curr != nullptr) {
        cout << "[" << setw(3) << setfill('0') << curr->data.stt << setfill(' ') << "]";
        if (curr->next != nullptr) cout << " -> ";
        curr = curr->next;
    }
}

void cuaThuTucGoiKhach(vector<Cuathutuc>& dsCua) {
    cout << "\n--- NGHIEP VU: CUA THU TUC GOI KHACH ---\n";
    hienThiDanhSachCua(dsCua);

    string maCua = inputNonEmptyString("Nhap Ma cua can goi khach (VD: C01): ");
    int idx = binarySearchByOfficeId(dsCua, maCua);

    if (idx == -1) {
        cout << "  [Loi] Khong tim thay cua co ma '" << maCua << "'!\n";
        return;
    }

    Cuathutuc& cua = dsCua[idx];
    if (cua.status != "Dang mo") {
        cout << "  [Thong bao] Cua " << cua.office_id << " dang '" << cua.status << "', khong the goi khach!\n";
        return;
    }

    KhachHang khDuocGoi;
    if (!pop(cua.hangDoi, khDuocGoi)) {
        cout << "  [Thong bao] Hang doi tai cua " << cua.office_id << " hien dang trong!\n";
    } else {
        cout << "\n  +--------------------------------------------------------+\n";
        cout << "  |                  THONG BAO GOI KHACH                   |\n";
        cout << "  +--------------------------------------------------------+\n";
        cout << "    Moi khach so : [" << setw(3) << setfill('0') << khDuocGoi.stt << setfill(' ') << "]\n";
        cout << "    Ho va ten    : " << khDuocGoi.tenKhach << "\n";
        cout << "    Dich vu      : " << khDuocGoi.mucDich << "\n";
        cout << "    Vao quay     : [" << cua.office_id << "] " << cua.counter_name << "\n";
        cout << "  +--------------------------------------------------------+\n";
    }
}

void hienThiManHinhCho(const vector<Cuathutuc>& dsCua) {
    cout << "\n================================================================================\n";
    cout << "                   MAN HINH HIEN THI THONG TIN GOI SO (CHO)                     \n";
    cout << "================================================================================\n";
    for (const auto& cua : dsCua) {
        cout << "Quay [" << cua.office_id << "] - " << left << setw(26) << cua.counter_name
             << " | TT: " << left << setw(12) << cua.status << " | ";

        if (cua.status != "Dang mo") {
            cout << "(Quay ngung tiep nhan)\n";
            continue;
        }

        KhachHang khTiepTheo;
        if (front(cua.hangDoi, khTiepTheo)) {
            cout << "Chuan bi: [" << setw(3) << setfill('0') << khTiepTheo.stt << setfill(' ')
                 << "] " << khTiepTheo.tenKhach << "\n";
            cout << "   -> Hang cho: ";
            inDanhSachChoCuaQuay(cua.hangDoi);
            cout << "\n";
        } else {
            cout << "Chuan bi: [Trong]\n";
        }
    }
    cout << "================================================================================\n";
}

// ============================================================================
// TIEN ICH DEMO: TAO DU LIEU GIA LAP (KE THUA TU MD1)
// ============================================================================
void taoDuLieuMau(vector<Cuathutuc>& dsCua, int& sttTuDong) {
    string ho[6] = {"Nguyen", "Tran", "Le", "Pham", "Hoang", "Vo"};
    string ten[5] = {"Van An", "Thi Binh", "Minh Cuong", "Thu Dung", "Gia Huy"};
    int soLuong = inputValidInt("Nhap so luong khach mau muon sinh (1-50): ", 1, 50);

    vector<int> cuaDangMo;
    for (size_t i = 0; i < dsCua.size(); ++i) {
        if (dsCua[i].status == "Dang mo") cuaDangMo.push_back(static_cast<int>(i));
    }

    if (cuaDangMo.empty()) {
        cout << "  [Canh bao] Khong co cua nao dang mo de phan bo khach!\n";
        return;
    }

    for (int i = 0; i < soLuong; ++i) {
        int idxCua = cuaDangMo[rand() % cuaDangMo.size()];
        sttTuDong = (sttTuDong % 999) + 1;
        string fullName = ho[rand() % 6] + " " + ten[rand() % 5];
        string phone = "09" + to_string(10000000 + rand() % 89999999);
        KhachHang kh{sttTuDong, fullName, phone, dsCua[idxCua].counter_name, getCurrentTime()};
        push(dsCua[idxCua].hangDoi, kh);
    }
    cout << "  [Thanh cong] Da sinh ngau nhien " << soLuong << " khach hang vao cac quay dang mo!\n";
}

// ============================================================================
// MODULE 5: CHUONG TRINH CHINH & MENU DIEU KHIEN
// ============================================================================
int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    vector<Cuathutuc> dsCuaThuTuc;
    khoiTaoCuaThuTuc(dsCuaThuTuc);
    int sttHeThong = 0; // Tang tu 001 -> 999

    int choice;
    do {
        cout << "\n************************************************************\n";
        cout << "      HE THONG QUAN LY XEP HANG & CUA THU TUC TU DONG       \n";
        cout << "************************************************************\n";
        cout << "  1. [Khach hang] Lay so thu tu giao dich / kham benh (MD3)\n";
        cout << "  2. [Nhan vien]  Goi khach hang tiep theo vao quay   (MD4)\n";
        cout << "  3. [Man hinh]   Hien thi bang goi so & hang cho     (MD4)\n";
        cout << "  4. [Quan ly]    Xem danh sach & Tim kiem cua        (MD2)\n";
        cout << "  5. [Quan ly]    Them cua thu tuc / Cap nhat TT      (MD2)\n";
        cout << "  6. [Test Demo]  Sinh ngau nhien khach hang mau      (MD1)\n";
        cout << "  0. Thoat chuong trinh & Giai phong bo nho\n";
        cout << "------------------------------------------------------------\n";

        choice = inputValidInt("Nhap chuc nang can thao tac (0-6): ", 0, 6);

        switch (choice) {
            case 1:
                khachHangLaySo(dsCuaThuTuc, sttHeThong);
                break;
            case 2:
                cuaThuTucGoiKhach(dsCuaThuTuc);
                break;
            case 3:
                hienThiManHinhCho(dsCuaThuTuc);
                break;
            case 4: {
                hienThiDanhSachCua(dsCuaThuTuc);
                int sub = inputValidInt("Ban co muon tim kiem chi tiet 1 cua? (1: Co, 0: Khong): ", 0, 1);
                if (sub == 1) {
                    string ma = inputNonEmptyString("Nhap Ma cua can tim: ");
                    int idx = binarySearchByOfficeId(dsCuaThuTuc, ma);
                    if (idx != -1) {
                        cout << "  -> Tim thay: [" << dsCuaThuTuc[idx].office_id << "] "
                             << dsCuaThuTuc[idx].counter_name << " | Trang thai: "
                             << dsCuaThuTuc[idx].status << " | Dang cho: "
                             << dsCuaThuTuc[idx].hangDoi.count << " khach.\n";
                    } else {
                        cout << "  -> Khong tim thay cua co ma '" << ma << "'.\n";
                    }
                }
                break;
            }
            case 5: {
                cout << "  1. Them cua thu tuc moi\n  2. Cap nhat trang thai cua hien co\n";
                int sub = inputValidInt("Lua chon (1-2): ", 1, 2);
                if (sub == 1) themCuaThuTucMoi(dsCuaThuTuc);
                else capNhatTrangThaiCua(dsCuaThuTuc);
                break;
            }
            case 6:
                taoDuLieuMau(dsCuaThuTuc, sttHeThong);
                break;
            case 0:
                cout << "\nDang giai phong toan bo hang doi (Queue) tren bo nho Heap...\n";
                for (auto& cua : dsCuaThuTuc) {
                    destroyQueue(cua.hangDoi);
                }
                cout << "Da giai phong bo nho an toan. Ket thuc chuong trinh!\n";
                break;
        }
    } while (choice != 0);

    return 0;
}