#pragma once

#include <string>
#include <vector>
#include <algorithm>
#include "Khachhang.h"
#include "Queue.h"

struct Cuathutuc
{
    std::string office_id;
    std::string counter_name;
    std::string status; // "Dang mo", "Tam dong", "Dang bao tri"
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