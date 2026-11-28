#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Cuathutuc.h"

namespace md_goikhach
{

    // MODULE 4 - CHUC NANG GOI KHACH (lay tu Module4 tv4.cpp, dung Cuathutuc.h)
    inline void goiKhach(std::vector<Cuathutuc> &dsCua, const std::string &maCua)
    {
        std::string idChuan = toUpperCase(maCua);

        // Tim cua theo ma cua
        for (size_t i = 0; i < dsCua.size(); i++)
        {
            if (dsCua[i].office_id == idChuan)
            {
                if (dsCua[i].status != "Đang mở" && dsCua[i].status != "Dang mo")
                {
                    std::cout << "Cua dang tam ngung hoat dong!\n";
                    return;
                }

                if (isEmpty(dsCua[i].hangDoi))
                {
                    std::cout << "Hien tai cua chua co khach cho.\n";
                    return;
                }

                // Lay khach dau tien ra khoi hang doi
                KhachHang kh{};
                pop(dsCua[i].hangDoi, kh);

                std::cout << "\n========== GOI KHACH ==========\n";
                std::cout << "Cua: " << dsCua[i].counter_name << '\n';
                std::cout << "Moi khach co so thu tu: " << kh.stt << '\n';
                std::cout << "Ho ten: " << kh.tenKhach << '\n';
                std::cout << "Muc dich: " << kh.mucDich << '\n';
                std::cout << "Vui long den " << dsCua[i].counter_name
                          << " de duoc phuc vu.\n";
                return;
            }
        }

        std::cout << "Khong tim thay cua co ma " << idChuan << ".\n";
    }

    // MODULE 4 - HIEN THI MAN HINH CHO (lay tu Module4 tv4.cpp, dung Cuathutuc.h)
    inline void hienThiManHinhCho(const std::vector<Cuathutuc> &dsCua)
    {
        std::cout << "\n========== MAN HINH CHO ==========\n";

        for (const Cuathutuc &cua : dsCua)
        {
            std::cout << "\n"
                      << cua.counter_name << " (Ma cua: "
                      << cua.office_id << ")\n";

            if (cua.status != "Đang mở" && cua.status != "Dang mo")
            {
                std::cout << "Cua tam ngung hoat dong.\n";
                continue;
            }

            if (isEmpty(cua.hangDoi))
            {
                std::cout << "Khong co khach dang cho.\n";
                continue;
            }

            // Duyet hang doi lien ket tu frontNode -> rearNode ma khong lam mat du lieu goc
            std::cout << "Cac so thu tu sap duoc goi: ";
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