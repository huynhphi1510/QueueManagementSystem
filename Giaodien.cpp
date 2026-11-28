#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <cassert>

#ifdef _WIN32
#include <windows.h>
#endif

#include "Cuathutuc.h"
#include "Khachhanglayso.cpp"
#include "Goikhach.cpp"

inline void thietLapUTF8Console()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

inline void khoiTaoCuaThuTuc(std::vector<Cuathutuc> &dsCua)
{
    dsCua.clear();
    dsCua.push_back({"C01", "Tiếp nhận hồ sơ và đăng ký", "Đang mở", Queue()});
    dsCua.push_back({"C02", "Thu phí & Thanh toán", "Đang mở", Queue()});
    dsCua.push_back({"C03", "Trả kết quả và tư vấn", "Tạm đóng", Queue()});
    std::sort(dsCua.begin(), dsCua.end(), compareByOfficeId);
}

size_t utf8Length(const std::string& str) {
    size_t len = 0;
    for (unsigned char c : str) {
        // Trong UTF-8, các byte phụ luôn bắt đầu bằng bit 10xxxxxx (0x80 đến 0xBF)
        if ((c & 0xC0) != 0x80) {
            len++;
        }
    }
    return len;
}

// Hàm in chuỗi có căn lề chuẩn cho cả tiếng Việt có dấu
std::string padRight(const std::string& str, size_t width) {
    size_t visibleLen = utf8Length(str);
    if (visibleLen >= width) return str;
    return str + std::string(width - visibleLen, ' ');
}

inline void hienThiDanhSachCua(const std::vector<Cuathutuc> &dsCua)
{
    std::cout << "\n+--------+--------------------------------+---------------+----------+\n";
    std::cout << "| " << padRight("Mã Cửa", 6)
              << " | " << padRight("Tên Quầy / Phòng Ban", 30)
              << " | " << padRight("Trạng Thái", 13)
              << " | " << padRight("Đang Chờ", 8) << " |\n";
    std::cout << "+--------+--------------------------------+---------------+----------+\n";

    for (const auto &cua : dsCua)
    {
        std::cout << "| " << std::left << std::setw(6) << cua.office_id
                  << " | " << padRight(cua.counter_name, 30)
                  << " | " << padRight(cua.status, 13)
                  << " | " << std::right << std::setw(8) << cua.hangDoi.count << " |\n";
    }
    std::cout << "+--------+--------------------------------+---------------+----------+\n";
}

inline void clearInputBuffer()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

inline int inputValidInt(const std::string &prompt, int minVal, int maxVal)
{
    int value;
    while (true)
    {
        std::cout << prompt;
        if (std::cin >> value)
        {
            if (value >= minVal && value <= maxVal)
            {
                clearInputBuffer();
                return value;
            }
            std::cout << "  [Lỗi] Lựa chọn ngoài phạm vi [" << minVal << " - " << maxVal << "]! Vui lòng nhập lại.\n";
        }
        else
        {
            std::cout << "  [Lỗi] Dữ liệu sai định dạng! Vui lòng chỉ nhập số nguyên.\n";
            clearInputBuffer();
        }
    }
}

inline std::string inputNonEmptyString(const std::string &prompt)
{
    std::string input;
    while (true)
    {
        std::cout << prompt;
        std::getline(std::cin, input);
        if (!input.empty())
            return input;
        std::cout << "  [Lỗi] Dữ liệu không được để trống! Vui lòng nhập lại.\n";
    }
}

inline void capNhatTrangThaiCua(std::vector<Cuathutuc> &dsCua)
{
    hienThiDanhSachCua(dsCua);
    std::string maCua = toUpperCase(inputNonEmptyString("Nhập Mã cửa cần cập nhật trạng thái: "));
    int idx = binarySearchByOfficeId(dsCua, maCua);

    if (idx == -1)
    {
        std::cout << "  [Lỗi] Không tìm thấy mã cửa '" << maCua << "'!\n";
        return;
    }

    std::cout << "Chọn trạng thái mới cho cửa " << maCua << ":\n";
    std::cout << "  1. Đang mở\n  2. Tạm đóng\n  3. Đang bảo trì\n";
    int st = inputValidInt("Lựa chọn (1-3): ", 1, 3);
    if (st == 1)
        dsCua[idx].status = "Đang mở";
    else if (st == 2)
        dsCua[idx].status = "Tạm đóng";
    else
        dsCua[idx].status = "Đang bảo trì";

    std::cout << "  [Thành công] Đã cập nhật trạng thái cửa " << maCua << " thành '" << dsCua[idx].status << "'.\n";
}

inline void cuaThuTucGoiKhach(std::vector<Cuathutuc> &dsCua)
{
    std::cout << "\n--- NGHIỆP VỤ: CỬA THỦ TỤC GỌI KHÁCH ---\n";
    hienThiDanhSachCua(dsCua);
    std::string maCua = toUpperCase(inputNonEmptyString("Nhập Mã cửa cần gọi khách (VD: C01): "));
    md_goikhach::goiKhach(dsCua, maCua);
}

inline void hienThiManHinhCho(const std::vector<Cuathutuc> &dsCua)
{
    md_goikhach::hienThiManHinhCho(dsCua);
}

inline void runTestCases()
{
    thietLapUTF8Console();
    std::cout << "=== BẮT ĐẦU CHẠY TEST CASES ===\n";

    Queue qBaoCao;
    qBaoCao.init();
    qBaoCao.enqueue({1, "Nguyễn Văn Test", "0900000001", "Khám bệnh", "08:00"});
    assert(!qBaoCao.isEmpty() && qBaoCao.getFront().stt == 1);
    qBaoCao.dequeue();
    assert(qBaoCao.isEmpty());
    std::cout << "[PASS] Case 1: Các hàm Queue nguyên bản (init, enqueue, getFront, dequeue)\n";

    std::vector<Cuathutuc> dsCua;
    khoiTaoCuaThuTuc(dsCua);
    int stt = 1000;

    int idxC01 = binarySearchByOfficeId(dsCua, "C01");
    int idxC03 = binarySearchByOfficeId(dsCua, "C03");
    int idxNone = binarySearchByOfficeId(dsCua, "C99");
    assert(idxC01 != -1 && dsCua[idxC01].status == "Đang mở");
    assert(idxC03 != -1 && dsCua[idxC03].status == "Tạm đóng");
    assert(idxNone == -1);
    std::cout << "[PASS] Case 2: Tìm kiếm nhị phân & kiểm tra trạng thái cửa\n";

    KhachHang kh1{}, kh2{}, khDong{};
    bool ok1 = md_layso::capSoChoKhach(dsCua, stt, "Nguyễn Văn An", "0912345678", "C01", kh1);
    bool ok2 = md_layso::capSoChoKhach(dsCua, stt, "Trần Thị Bình", "0987654321", "C01", kh2);
    bool okDong = md_layso::capSoChoKhach(dsCua, stt, "Lê Văn Cường", "0909123456", "C03", khDong);
    assert(ok1 && ok2 && !okDong);
    assert(dsCua[idxC01].hangDoi.count == 2);
    hienThiManHinhCho(dsCua);
    std::cout << "[PASS] Case 3: Cấp số & hiển thị màn hình chờ\n";

    md_goikhach::goiKhach(dsCua, "C01");
    assert(dsCua[idxC01].hangDoi.count == 1);

    for (auto &cua : dsCua)
    {
        destroyQueue(cua.hangDoi);
        assert(isEmpty(cua.hangDoi) && cua.hangDoi.count == 0);
    }
    std::cout << "[PASS] Case 4: Gọi khách FIFO & giải phóng bộ nhớ Queue\n";
    std::cout << "=== HOÀN TẤT TẤT CẢ TEST CASES ===\n";
}

inline void runInteractiveMenu()
{
    thietLapUTF8Console();
    std::vector<Cuathutuc> dsCuaThuTuc;
    khoiTaoCuaThuTuc(dsCuaThuTuc);
    int sttHeThong = 1000;

    int choice;
    do
    {
        std::cout << "\n******************************************************\n";
        std::cout << "   HỆ THỐNG QUẢN LÝ XẾP HÀNG & CỬA THỦ TỤC TỰ ĐỘNG    \n";
        std::cout << "******************************************************\n";
        std::cout << "1. [Khách hàng] Lấy số thứ tự giao dịch\n";
        std::cout << "2. [Nhân viên]  Gọi khách hàng tiếp theo\n";
        std::cout << "3. [Màn hình]   Hiển thị bảng gọi số chờ\n";
        std::cout << "4. [Quản lý]    Xem danh sách & Tìm kiếm cửa\n";
        std::cout << "5. [Quản lý]    Cập nhật trạng thái cửa thủ tục\n";
        std::cout << "6. [Quản lý]    Thêm cửa thủ tục mới\n";
        std::cout << "7. [Quản lý]    Sửa thông tin cửa thủ tục\n";
        std::cout << "0. Thoát chương trình & Giải phóng bộ nhớ\n";
        std::cout << "------------------------------------------------------\n";
        choice = inputValidInt("Nhập chức năng cần thao tác (0-7): ", 0, 7);

        switch (choice)
        {
        case 1:
            md_layso::khachHangLaySo(dsCuaThuTuc, sttHeThong);
            break;
        case 2:
            cuaThuTucGoiKhach(dsCuaThuTuc);
            break;
        case 3:
            hienThiManHinhCho(dsCuaThuTuc);
            break;
        case 4:
        {
            hienThiDanhSachCua(dsCuaThuTuc);
            int sub = inputValidInt("Bạn có muốn tìm kiếm chi tiết 1 cửa? (1: Có, 0: Không): ", 0, 1);
            if (sub == 1)
            {
                std::string ma = toUpperCase(inputNonEmptyString("Nhập Mã cửa cần tìm: "));
                int idx = binarySearchByOfficeId(dsCuaThuTuc, ma);
                if (idx != -1)
                {
                    std::cout << "  -> Tìm thấy: [" << dsCuaThuTuc[idx].office_id << "] "
                              << dsCuaThuTuc[idx].counter_name << " | Trạng thái: "
                              << dsCuaThuTuc[idx].status << " | Số khách đang chờ: "
                              << dsCuaThuTuc[idx].hangDoi.count << "\n";
                }
                else
                {
                    std::cout << "  -> Không tìm thấy cửa có mã '" << ma << "'.\n";
                }
            }
            break;
        }
        case 5:
            capNhatTrangThaiCua(dsCuaThuTuc);
            break;
        case 6:
            addOfficeWindow(dsCuaThuTuc);
            break;
        case 7:
            updateOfficeWindow(dsCuaThuTuc);
            break;
        case 0:
            std::cout << "\nĐang giải phóng toàn bộ hàng đợi (Queue) trên bộ nhớ Heap...\n";
            for (auto &cua : dsCuaThuTuc)
            {
                destroyQueue(cua.hangDoi);
            }
            std::cout << "Đã giải phóng bộ nhớ an toàn. Kết thúc chương trình!\n";
            break;
        }
    } while (choice != 0);
}

