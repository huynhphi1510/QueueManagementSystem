#pragma once

#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#include <cctype>
#include <limits>
#include "Cuathutuc.h"

namespace md_layso
{

    const int NUM_PURPOSES = 4;
    const int MAX_TICKET_NUMBER = 999;
    const int MAX_QUEUE_SIZE = 50;

    struct Purpose
    {
        int id;
        std::string name;
    };

    const Purpose PURPOSES[NUM_PURPOSES] = {
        {1, "Nop ho so"},
        {2, "Nhan ket qua"},
        {3, "Tra cuu - Tu van"},
        {4, "Thanh toan le phi"}};

    struct Ticket
    {
        int number;
        std::string customer_name;
        std::string phone;
        int purpose_id;
        std::string issued_time;
    };

    typedef Ticket Item;

    struct TicketNode
    {
        Item data;
        TicketNode *next;
    };

    struct TicketQueue
    {
        TicketNode *front;
        TicketNode *rear;
        int size;
    };

    struct TicketSystem
    {
        TicketQueue queues[NUM_PURPOSES];
        int lastNumber;
    };

    inline void init(TicketQueue &q)
    {
        q.front = nullptr;
        q.rear = nullptr;
        q.size = 0;
    }

    inline bool isEmpty(const TicketQueue &q)
    {
        return q.front == nullptr;
    }

    inline void enqueue(TicketQueue &q, Item val)
    {
        TicketNode *newNode = new TicketNode{val, nullptr};
        if (isEmpty(q))
        {
            q.front = newNode;
        }
        else
        {
            q.rear->next = newNode;
        }
        q.rear = newNode;
        q.size++;
    }

    inline bool dequeue(TicketQueue &q, Item &out)
    {
        if (isEmpty(q))
            return false;
        TicketNode *tmp = q.front;
        out = tmp->data;
        q.front = q.front->next;
        if (q.front == nullptr)
        {
            q.rear = nullptr;
        }
        delete tmp;
        q.size--;
        return true;
    }

    inline bool front(const TicketQueue &q, Item &out)
    {
        if (isEmpty(q))
            return false;
        out = q.front->data;
        return true;
    }

    inline void destroy(TicketQueue &q)
    {
        Item tmp;
        while (dequeue(q, tmp))
        {
        }
    }

    inline void initSystem(TicketSystem &sys)
    {
        for (int i = 0; i < NUM_PURPOSES; ++i)
        {
            init(sys.queues[i]);
        }
        sys.lastNumber = 0;
    }

    inline void destroySystem(TicketSystem &sys)
    {
        for (int i = 0; i < NUM_PURPOSES; ++i)
        {
            destroy(sys.queues[i]);
        }
    }

    inline std::string trim(const std::string &s)
    {
        size_t a = s.find_first_not_of(" \t\r\n");
        if (a == std::string::npos)
            return "";
        size_t b = s.find_last_not_of(" \t\r\n");
        return s.substr(a, b - a + 1);
    }

    inline bool isValidName(const std::string &name)
    {
        std::string s = trim(name);
        return !s.empty() && s.size() <= 50;
    }

    inline bool isValidPhone(const std::string &phone)
    {
        if (phone.size() < 9 || phone.size() > 11)
            return false;
        for (size_t i = 0; i < phone.size(); ++i)
        {
            if (!std::isdigit(static_cast<unsigned char>(phone[i])))
                return false;
        }
        return true;
    }

    inline bool isValidPurpose(int purposeId)
    {
        return purposeId >= 1 && purposeId <= NUM_PURPOSES;
    }

    inline bool canIssueTicket(const TicketSystem &sys, int purposeId)
    {
        return sys.queues[purposeId - 1].size < MAX_QUEUE_SIZE;
    }

    inline std::string getCurrentTime()
    {
        std::time_t now = std::time(nullptr);
        char buf[32];
        std::strftime(buf, sizeof(buf), "%H:%M:%S %d/%m/%Y", std::localtime(&now));
        return std::string(buf);
    }

    inline int generateTicketNumber(TicketSystem &sys)
    {
        sys.lastNumber = (sys.lastNumber % MAX_TICKET_NUMBER) + 1;
        return sys.lastNumber;
    }

    inline int issueTicket(TicketSystem &sys, const std::string &name, const std::string &phone,
                           int purposeId, Ticket &out)
    {
        if (!isValidName(name))
            return 1;
        if (!isValidPhone(phone))
            return 2;
        if (!isValidPurpose(purposeId))
            return 3;
        if (!canIssueTicket(sys, purposeId))
            return 4;

        out.number = generateTicketNumber(sys);
        out.customer_name = trim(name);
        out.phone = phone;
        out.purpose_id = purposeId;
        out.issued_time = getCurrentTime();

        enqueue(sys.queues[purposeId - 1], out);
        return 0;
    }

    inline void printTicket(const KhachHang &kh, const Cuathutuc &cua, const std::string &thoiGian)
    {
        std::cout << "\n  +==========================================+\n";
        std::cout << "  |             PHIẾU SỐ THỨ TỰ              |\n";
        std::cout << "  +==========================================+\n";
        std::cout << "    Số thứ tự   : " << std::setw(3) << std::setfill('0') << kh.stt
                  << std::setfill(' ') << "\n";
        std::cout << "    Khách hàng  : " << kh.tenKhach << "\n";
        std::cout << "    Số ĐT       : " << kh.sdt << "\n";
        std::cout << "    Mục đích    : " << kh.mucDich << "\n";
        std::cout << "    Quầy phục vụ: [" << cua.office_id << "] " << cua.counter_name << "\n";
        std::cout << "    Thời gian   : " << thoiGian << "\n";
        std::cout << "    Trước bạn   : " << (cua.hangDoi.count - 1) << " người đang chờ\n";
        std::cout << "  +==========================================+\n";
    }

    // Hàm cầu nối để cấp số trực tiếp vào danh sách Cuathutuc khi chạy chung với Giaodien/main
    inline bool capSoVaoCuaThuTuc(std::vector<Cuathutuc> &dsCua, int &sttTuDong,
                                  const std::string &ten, const std::string &sdt,
                                  const std::string &maCua, KhachHang &outKh)
    {
        std::string tenGon = trim(ten);
        std::string sdtGon = trim(sdt);
        if (!isValidName(tenGon) || !isValidPhone(sdtGon))
        {
            return false;
        }

        int idx = binarySearchByOfficeId(dsCua, toUpperCase(maCua));
        if (idx == -1 || (dsCua[idx].status != "Đang mở" && dsCua[idx].status != "Dang mo"))
        {
            return false;
        }

        sttTuDong = (sttTuDong % MAX_TICKET_NUMBER) + 1;
        outKh = KhachHang{sttTuDong, tenGon, sdtGon, dsCua[idx].counter_name, getCurrentTime()};
        push(dsCua[idx].hangDoi, outKh);
        return true;
    }

    inline bool capSoChoKhach(std::vector<Cuathutuc> &dsCua, int &sttTuDong,
                              const std::string &ten, const std::string &sdt,
                              const std::string &maCua, KhachHang &outKh)
    {
        std::string tenGon = trim(ten);
        std::string sdtGon = trim(sdt);
        if (!isValidName(tenGon) || !isValidPhone(sdtGon))
        {
            return false;
        }

        int idx = binarySearchByOfficeId(dsCua, toUpperCase(maCua));
        if (idx == -1 || (dsCua[idx].status != "Đang mở" && dsCua[idx].status != "Dang mo"))
        {
            return false;
        }

        sttTuDong = (sttTuDong % MAX_TICKET_NUMBER) + 1;
        outKh = KhachHang{sttTuDong, tenGon, sdtGon, dsCua[idx].counter_name, getCurrentTime()};
        push(dsCua[idx].hangDoi, outKh);
        printTicket(outKh, dsCua[idx], outKh.thoiGianLaySo);
        return true;
    }

    inline void khachHangLaySo(std::vector<Cuathutuc> &dsCua, int &sttTuDong)
    {
        if (dsCua.empty())
        {
            std::cout << "  [Lỗi] Chưa có cửa thủ tục nào!\n";
            return;
        }

        std::cout << "\n--- NGHIỆP VỤ: KHÁCH HÀNG LẤY SỐ ---\n";
        for (size_t i = 0; i < dsCua.size(); ++i)
        {
            std::cout << "  " << (i + 1) << ". [" << dsCua[i].office_id << "] "
                      << dsCua[i].counter_name << " (" << dsCua[i].status << ")\n";
        }

        std::string ten;
        do
        {
            std::cout << "Họ và tên: ";
            std::getline(std::cin, ten);
            if (!isValidName(ten))
            {
                std::cout << "  [!] Tên không hợp lệ (không để trống, tối đa 50 ký tự).\n";
            }
        } while (!isValidName(ten));

        std::string sdt;
        do
        {
            std::cout << "Số điện thoại (9-11 chữ số): ";
            std::getline(std::cin, sdt);
            sdt = trim(sdt);
            if (!isValidPhone(sdt))
            {
                std::cout << "  [!] Số điện thoại không hợp lệ.\n";
            }
        } while (!isValidPhone(sdt));

        int chon = 0;
        while (true)
        {
            std::cout << "Chọn cửa / dịch vụ (1-" << dsCua.size() << "): ";
            if (std::cin >> chon && chon >= 1 && chon <= static_cast<int>(dsCua.size()))
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
            std::cout << "  [!] Lựa chọn không hợp lệ.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        Cuathutuc &cua = dsCua[chon - 1];
        if (cua.status != "Đang mở" && cua.status != "Dang mo")
        {
            std::cout << "  [Cảnh báo] Cửa " << cua.office_id << " hiện đang '"
                      << cua.status << "', không thể cấp số!\n";
            return;
        }

        KhachHang khMoi{};
        capSoChoKhach(dsCua, sttTuDong, ten, sdt, cua.office_id, khMoi);
    }

} // namespace md_layso