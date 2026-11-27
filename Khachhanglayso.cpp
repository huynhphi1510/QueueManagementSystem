#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
#include <cctype>
#include <limits>
#include "Cuathutuc.h"

namespace md_layso {

inline std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

inline bool isValidName(const std::string& name) {
    std::string s = trim(name);
    return !s.empty() && s.size() <= 50;
}

inline bool isValidPhone(const std::string& phone) {
    if (phone.size() < 9 || phone.size() > 11) return false;
    for (size_t i = 0; i < phone.size(); ++i) {
        if (!std::isdigit(static_cast<unsigned char>(phone[i]))) return false;
    }
    return true;
}

inline std::string getCurrentTime() {
    std::time_t now = std::time(nullptr);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%H:%M:%S %d/%m/%Y", std::localtime(&now));
    return std::string(buf);
}

inline void inPhieuSoThuTu(const KhachHang& kh, const Cuathutuc& cua, const std::string& thoiGian) {
    std::cout << "\n  +==========================================+\n";
    std::cout << "  |             PHIẾU SỐ THỨ TỰ              |\n";
    std::cout << "  +==========================================+\n";
    std::cout << "    Số thứ tự   : " << std::setw(3) << std::setfill('0') << kh.stt
              << std::setfill(' ') << "\n";
    std::cout << "    Khách hàng  : " << kh.tenKhach << "\n";
    std::cout << "    Mục đích    : " << kh.mucDich << "\n";
    std::cout << "    Quầy phục vụ: [" << cua.office_id << "] " << cua.counter_name << "\n";
    std::cout << "    Thời gian   : " << thoiGian << "\n";
    std::cout << "    Trước bạn   : " << (cua.hangDoi.count - 1) << " người đang chờ\n";
    std::cout << "  +==========================================+\n";
}

// Hàm cấp số lập trình / test case (trả về true nếu cấp số thành công)
inline bool capSoChoKhach(std::vector<Cuathutuc>& dsCua, int& sttTuDong,
                         const std::string& ten, const std::string& sdt,
                         const std::string& maCua, KhachHang& outKh) {
    std::string tenGon = trim(ten);
    if (!isValidName(tenGon) || !isValidPhone(trim(sdt))) {
        return false;
    }

    int idx = binarySearchByOfficeId(dsCua, maCua);
    if (idx == -1 || (dsCua[idx].status != "Đang mở" && dsCua[idx].status != "Dang mo")) {
        return false;
    }

    sttTuDong = (sttTuDong % 999) + 1;
    outKh = KhachHang{sttTuDong, tenGon, dsCua[idx].counter_name};
    push(dsCua[idx].hangDoi, outKh);
    inPhieuSoThuTu(outKh, dsCua[idx], getCurrentTime());
    return true;
}

// Hàm nhập liệu tương tác trên console (gọi từ menu)
inline void khachHangLaySo(std::vector<Cuathutuc>& dsCua, int& sttTuDong) {
    if (dsCua.empty()) {
        std::cout << "  [Lỗi] Chưa có cửa thủ tục nào!\n";
        return;
    }

    std::cout << "\n--- NGHIỆP VỤ: KHÁCH HÀNG LẤY SỐ ---\n";
    for (size_t i = 0; i < dsCua.size(); ++i) {
        std::cout << "  " << (i + 1) << ". [" << dsCua[i].office_id << "] "
                  << dsCua[i].counter_name << " (" << dsCua[i].status << ")\n";
    }

    std::string ten;
    do {
        std::cout << "Họ và tên: ";
        std::getline(std::cin, ten);
        if (!isValidName(ten)) {
            std::cout << "  [!] Tên không hợp lệ (không để trống, tối đa 50 ký tự).\n";
        }
    } while (!isValidName(ten));

    std::string sdt;
    do {
        std::cout << "Số điện thoại (9-11 chữ số): ";
        std::getline(std::cin, sdt);
        sdt = trim(sdt);
        if (!isValidPhone(sdt)) {
            std::cout << "  [!] Số điện thoại không hợp lệ.\n";
        }
    } while (!isValidPhone(sdt));

    int chon = 0;
    while (true) {
        std::cout << "Chọn cửa / dịch vụ (1-" << dsCua.size() << "): ";
        if (std::cin >> chon && chon >= 1 && chon <= static_cast<int>(dsCua.size())) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        std::cout << "  [!] Lựa chọn không hợp lệ.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    Cuathutuc& cua = dsCua[chon - 1];
    if (cua.status != "Đang mở" && cua.status != "Dang mo") {
        std::cout << "  [Cảnh báo] Cửa " << cua.office_id << " hiện đang '"
                  << cua.status << "', không thể cấp số!\n";
        return;
    }

    KhachHang khMoi{};
    capSoChoKhach(dsCua, sttTuDong, ten, sdt, cua.office_id, khMoi);
}

} // namespace md_layso