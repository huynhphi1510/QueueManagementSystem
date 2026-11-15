#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <limits>

struct Cuathutuc
{
    std::string office_id, counter_name, status;
};

inline bool compareByOfficeId(const Cuathutuc &a, const Cuathutuc &b)
{
    return a.office_id < b.office_id;
}

inline int binarySearchByOfficeId(const std::vector<Cuathutuc> &v, const std::string &id)
{
    auto it = std::lower_bound(v.begin(), v.end(), id,
                               [](const Cuathutuc &o, const std::string &key)
                               { return o.office_id < key; });
    if (it != v.end() && it->office_id == id)
        return static_cast<int>(it - v.begin());
    return -1;
}

inline void addOfficeWindow(std::vector<Cuathutuc> &v)
{
    Cuathutuc o;
    std::cout << "Enter Office ID: ";
    std::cin >> o.office_id;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    auto it = std::lower_bound(v.begin(), v.end(), o, compareByOfficeId);
    if (it != v.end() && it->office_id == o.office_id)
    {
        std::cout << "-> Office ID already exists!\n";
        return;
    }
    std::cout << "Enter Counter Name: ";
    std::getline(std::cin, o.counter_name);
    std::cout << "Enter Status: ";
    std::getline(std::cin, o.status);

    v.insert(it, std::move(o)); // no full sort needed
    std::cout << "-> Office window added successfully!\n";
}

inline void updateOfficeWindow(std::vector<Cuathutuc> &v)
{
    std::string id;
    std::cout << "Enter Office ID to edit: ";
    std::cin >> id;
    int i = binarySearchByOfficeId(v, id);
    if (i == -1)
    {
        std::cout << "-> Office window not found with ID: " << id << "\n";
        return;
    }

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //xóa sạch toàn bộ ký tự thừa trong bộ đệm, tránh tình trạng bị trôi lệnh getline khi người dùng nhập dữ liệu từ bàn phím.
    std::cout << "Enter new Counter Name: ";
    std::getline(std::cin, v[i].counter_name);
    std::cout << "Enter new Status: ";
    std::getline(std::cin, v[i].status);
    std::cout << "-> Office window updated successfully!\n";
}


