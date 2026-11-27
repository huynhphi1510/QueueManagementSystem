#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Cuathutuc.h"

namespace md_goikhach {

inline void goiKhach(std::vector<Cuathutuc>& dsCua, const std::string& maCua) {
    int idx = binarySearchByOfficeId(dsCua, maCua);
    if (idx == -1) {
        std::cout << "Không tìm thấy cửa có mã " << maCua << ".\n";
        return;
    }

    Cuathutuc& cua = dsCua[idx];
    if (cua.status != "Đang mở" && cua.status != "Dang mo") {
        std::cout << "Cửa hiện đang '" << cua.status << "'!\n";
        return;
    }

    KhachHang kh{};
    if (!pop(cua.hangDoi, kh)) {
        std::cout << "Hiện tại cửa chưa có khách chờ.\n";
        return;
    }

    std::cout << "\n========== GỌI KHÁCH ==========\n";
    std::cout << "Cửa: " << cua.counter_name << " (" << cua.office_id << ")\n";
    std::cout << "Mời khách có số thứ tự: " << kh.stt << '\n';
    std::cout << "Họ tên: " << kh.tenKhach << '\n';
    std::cout << "Mục đích: " << kh.mucDich << '\n';
    std::cout << "Vui lòng đến " << cua.counter_name << " để được phục vụ.\n";
}

inline void hienThiManHinhCho(const std::vector<Cuathutuc>& dsCua) {
    std::cout << "\n========== MÀN HÌNH CHỜ ==========\n";

    for (const auto& cua : dsCua) {
        std::cout << "\n" << cua.counter_name << " (Mã cửa: " << cua.office_id << ")\n";

        if (cua.status != "Đang mở" && cua.status != "Dang mo") {
            std::cout << "Cửa hiện đang '" << cua.status << "'.\n";
            continue;
        }

        if (isEmpty(cua.hangDoi)) {
            std::cout << "Không có khách đang chờ.\n";
            continue;
        }

        std::cout << "Các số thứ tự sắp được gọi: ";
        for (Node* curr = cua.hangDoi.frontNode; curr != nullptr; curr = curr->next) {
            std::cout << curr->data.stt;
            if (curr->next != nullptr) {
                std::cout << " -> ";
            }
        }
        std::cout << '\n';
    }
}

} // namespace md_goikhach