#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <iomanip>
#include <cassert>
#include "Cuathutuc.h"
#include "Khachhanglayso.cpp"

inline void khoiTaoCuaThuTuc(std::vector<Cuathutuc> &dsCua)
{
    dsCua.clear();
    dsCua.push_back({"C01", "Tiếp nhận hồ sơ và đăng ký", "Đang mở", Queue()});
    dsCua.push_back({"C02", "Thu phí & Thanh toán", "Đang mở", Queue()});
    dsCua.push_back({"C03", "Trả kết quả và tư vấn", "Tạm đóng", Queue()});
    std::sort(dsCua.begin(), dsCua.end(), compareByOfficeId);
}

inline void hienThiDanhSachCua(const std::vector<Cuathutuc> &dsCua)
{
    std::cout << "\n+--------+--------------------------------+---------------+----------+\n";
    std::cout << "| Mã Cửa | Tên Quầy / Phòng Ban           | Trạng Thái    | Đang Chờ |\n";
    std::cout << "+--------+--------------------------------+---------------+----------+\n";
    for (const auto &cua : dsCua)
    {
        std::cout << "| " << std::left << std::setw(6) << cua.office_id
                  << " | " << std::left << std::setw(30) << cua.counter_name
                  << " | " << std::left << std::setw(13) << cua.status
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



inline void cuaThuTucGoiKhach(std::vector<Cuathutuc> &dsCua)
{
    std::cout << "\n--- NGHIỆP VỤ: CỬA THỦ TỤC GỌI KHÁCH ---\n";
    hienThiDanhSachCua(dsCua);

    std::string maCua = toUpperCase(inputNonEmptyString("Nhập Mã cửa cần gọi khách (VD: C01): "));
    int idx = binarySearchByOfficeId(dsCua, maCua);

    if (idx == -1)
    {
        std::cout << "  [Lỗi] Không tìm thấy cửa có mã '" << maCua << "'!\n";
        return;
    }

    Cuathutuc &cua = dsCua[idx];
    if (cua.status != "Đang mở" && cua.status != "Dang mo")
    {
        std::cout << "  [Thông báo] Cửa " << cua.office_id << " đang '" << cua.status << "', không thể gọi khách!\n";
        return;
    }

    KhachHang khDuocGoi{};
    if (!pop(cua.hangDoi, khDuocGoi))
    {
        std::cout << "  [Thông báo] Hàng đợi tại cửa " << cua.office_id << " hiện đang trống!\n";
    }
    else
    {
        std::cout << "\n  >>> MỜI KHÁCH HÀNG SỐ [" << khDuocGoi.stt << "] - "
                  << khDuocGoi.tenKhach << " VÀO CỬA " << cua.office_id
                  << " (" << cua.counter_name << ") <<<\n";
    }
}

inline void hienThiManHinhCho(const std::vector<Cuathutuc> &dsCua)
{
    std::cout << "\n==============================================================\n";
    std::cout << "           MÀN HÌNH HIỂN THỊ THÔNG TIN GỌI SỐ (CHỜ)           \n";
    std::cout << "==============================================================\n";
    for (const auto &cua : dsCua)
    {
        std::cout << "Quầy [" << cua.office_id << "] - " << std::left << std::setw(28) << cua.counter_name
                  << " | Trạng thái: " << std::left << std::setw(12) << cua.status << " | ";
        KhachHang khTiepTheo{};
        if (front(cua.hangDoi, khTiepTheo))
        {
            std::cout << "STT tiếp theo: [" << khTiepTheo.stt << "] (" << khTiepTheo.tenKhach << ")";
        }
        else
        {
            std::cout << "STT tiếp theo: [Trống]";
        }
        std::cout << "\n";
    }
    std::cout << "==============================================================\n";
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

inline void runTestCases()
{
    std::cout << "=== BẮT ĐẦU CHẠY TEST CASES ===\n";

    std::vector<Cuathutuc> dsCua;
    khoiTaoCuaThuTuc(dsCua);
    int stt = 1000;

    // Case 1: Tìm kiếm cửa có thật và không tồn tại
    int idxC01 = binarySearchByOfficeId(dsCua, "C01");
    int idxC03 = binarySearchByOfficeId(dsCua, "C03");
    int idxNone = binarySearchByOfficeId(dsCua, "C99");
    assert(idxC01 != -1 && dsCua[idxC01].status == "Đang mở");
    assert(idxC03 != -1 && dsCua[idxC03].status == "Tạm đóng");
    assert(idxNone == -1);
    std::cout << "[PASS] Case 1: Tìm kiếm & trạng thái cửa thủ tục\n";

    // Case 2: Lấy số từ module Khachhanglayso (cửa mở vs cửa tạm đóng)
    KhachHang kh1{}, kh2{}, khDong{};
    bool ok1 = md_layso::capSoChoKhach(dsCua, stt, "Nguyễn Văn An", "0912345678", "C01", kh1);
    bool ok2 = md_layso::capSoChoKhach(dsCua, stt, "Trần Thị Bình", "0987654321", "C01", kh2);
    bool okDong = md_layso::capSoChoKhach(dsCua, stt, "Lê Văn Cường", "0909123456", "C03", khDong);
    assert(ok1 && ok2 && !okDong);
    assert(dsCua[idxC01].hangDoi.count == 2);
    hienThiManHinhCho(dsCua);
    std::cout << "[PASS] Case 2: Lấy số & hiển thị màn hình chờ\n";

    // Case 3: Gọi khách (pop FIFO) tại C01
    KhachHang khGoi{};
    bool daGoi = pop(dsCua[idxC01].hangDoi, khGoi);
    assert(daGoi && khGoi.stt == kh1.stt && khGoi.tenKhach == "Nguyễn Văn An");
    assert(dsCua[idxC01].hangDoi.count == 1);
    std::cout << "[PASS] Case 3: Gọi khách FIFO (STT " << khGoi.stt << " - " << khGoi.tenKhach << ")\n";

    // Case 4: Giải phóng bộ nhớ tất cả hàng đợi
    for (auto &cua : dsCua)
    {
        destroyQueue(cua.hangDoi);
        assert(isEmpty(cua.hangDoi) && cua.hangDoi.count == 0);
    }
    std::cout << "[PASS] Case 4: Giải phóng bộ nhớ Queue sạch sẽ\n";
    std::cout << "=== HOÀN TẤT TEST CASES ===\n";
}

inline void runInteractiveMenu()
{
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
