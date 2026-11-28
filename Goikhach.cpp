#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Cuathutuc.h"

namespace md_goikhach
{

    // MODULE 4 - CHỨC NĂNG GỌI KHÁCH (lấy từ Module4 tv4.cpp, dùng Cuathutuc.h)
    inline void goiKhach(std::vector<Cuathutuc> &dsCua, const std::string &maCua)
    {
        std::string idChuan = toUpperCase(maCua);

        // Tìm cửa theo mã cửa
        for (size_t i = 0; i < dsCua.size(); i++)
        {
            if (dsCua[i].office_id == idChuan)
            {
                if (dsCua[i].status != "Đang mở" && dsCua[i].status != "Dang mo")
                {
                    std::cout << "Cửa đang tạm ngưng hoạt động!\n";
                    return;
                }

                if (isEmpty(dsCua[i].hangDoi))
                {
                    std::cout << "Hiện tại cửa chưa có khách chờ.\n";
                    return;
                }

                // Lấy khách đầu tiên ra khỏi hàng đợi
                KhachHang kh{};
                pop(dsCua[i].hangDoi, kh);

                std::cout << "\n========== GỌI KHÁCH ==========\n";
                std::cout << "Cửa: " << dsCua[i].counter_name << '\n';
                std::cout << "Mời khách có số thứ tự: " << kh.stt << '\n';
                std::cout << "Họ tên: " << kh.tenKhach << '\n';
                std::cout << "Mục đích: " << kh.mucDich << '\n';
                std::cout << "Vui lòng đến " << dsCua[i].counter_name
                          << " để được phục vụ.\n";
                return;
            }
        }

        std::cout << "Không tìm thấy cửa có mã " << idChuan << ".\n";
    }

    // MODULE 4 - HIỂN THỊ MÀN HÌNH CHỜ (lấy từ Module4 tv4.cpp, dùng Cuathutuc.h)
    inline void hienThiManHinhCho(const std::vector<Cuathutuc> &dsCua)
    {
        std::cout << "\n========== MÀN HÌNH CHỜ ==========\n";

        for (const Cuathutuc &cua : dsCua)
        {
            std::cout << "\n"
                      << cua.counter_name << " (Mã cửa: "
                      << cua.office_id << ")\n";

            if (cua.status != "Đang mở" && cua.status != "Dang mo")
            {
                std::cout << "Cửa tạm ngưng hoạt động.\n";
                continue;
            }

            if (isEmpty(cua.hangDoi))
            {
                std::cout << "Không có khách đang chờ.\n";
                continue;
            }

            // Duyệt hàng đợi liên kết từ frontNode -> rearNode mà không làm mất dữ liệu gốc
            std::cout << "Các số thứ tự sắp được gọi: ";
            for (Node *curr = cua.hangDoi.frontNode; curr != nullptr; curr = curr->next)
            {
                std::cout << curr->data.stt;
                if (curr->next != nullptr)
                {
                    std::cout << " -> ";
                }
            }
            std::cout << '\n';
        }
    }

} // namespace md_goikhach