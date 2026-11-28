#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>
#include <cctype>
#include "Khachhang.h"
#include "Queue.h"

struct Cuathutuc
{
    std::string office_id;
    std::string counter_name;
    std::string status;
    Queue hangDoi;
};

inline bool compareByOfficeId(const Cuathutuc &a, const Cuathutuc &b)
{
    return a.office_id < b.office_id;
}

inline int binarySearchByOfficeId(const std::vector<Cuathutuc> &dsCua, const std::string &targetId)
{
    auto it = std::lower_bound(dsCua.begin(), dsCua.end(), targetId,
                               [](const Cuathutuc &o, const std::string &key)
                               {
                                   return o.office_id < key;
                               });
    if (it != dsCua.end() && it->office_id == targetId)
    {
        return static_cast<int>(it - dsCua.begin());
    }
    return -1;
}

inline std::string toUpperCase(std::string s)
{
    for (char &ch : s)
    {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return s;
}

inline void addOfficeWindow(std::vector<Cuathutuc> &v)
{
    Cuathutuc o;
    std::cout << "Nhập Mã cửa: ";
    std::cin >> o.office_id;
    o.office_id = toUpperCase(o.office_id);
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    auto it = std::lower_bound(v.begin(), v.end(), o, compareByOfficeId);
    if (it != v.end() && it->office_id == o.office_id)
    {
        std::cout << "  [Lỗi] Mã cửa '" << o.office_id << "' đã tồn tại!\n";
        return;
    }

    std::cout << "Nhập Tên quầy / phòng ban: ";
    std::getline(std::cin, o.counter_name);
    std::cout << "Nhập Trạng thái (VD: Đang mở / Tạm đóng / Đang bảo trì): ";
    std::getline(std::cin, o.status);

    v.insert(it, std::move(o));
    std::cout << "  [Thành công] Đã thêm cửa thủ tục mới!\n";
}

inline void updateOfficeWindow(std::vector<Cuathutuc> &v)
{
    std::string id;
    std::cout << "Nhập Mã cửa cần sửa: ";
    std::cin >> id;
    id = toUpperCase(id);

    int i = binarySearchByOfficeId(v, id);
    if (i == -1)
    {
        std::cout << "  [Lỗi] Không tìm thấy cửa có mã: " << id << "\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Nhập Tên quầy mới: ";
    std::getline(std::cin, v[i].counter_name);
    std::cout << "Nhập Trạng thái mới: ";
    std::getline(std::cin, v[i].status);
    std::cout << "  [Thành công] Đã cập nhật thông tin cửa!\n";
}