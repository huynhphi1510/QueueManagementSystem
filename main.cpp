#include <iostream>
#include <cstdlib>
#include <ctime>
#include <windows.h>

#include "Giaodien.cpp"

int main()
{
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int mode = -1;
    do
    {
        std::cout << "\n==============================================\n";
        std::cout << "          CHỌN CHẾ ĐỘ KHỞI CHẠY CHƯƠNG TRÌNH   \n";
        std::cout << "==============================================\n";
        std::cout << "  1. Chạy bộ test cases tự động \n";
        std::cout << "  2. Chạy menu tương tác         \n";
        std::cout << "  0. Thoát\n";
        std::cout << "----------------------------------------------\n";
        std::cout << "Nhập lựa chọn (0-2): ";

        if (!(std::cin >> mode))
        {
            std::cout << "  [Lỗi] Vui lòng nhập số nguyên (0-2)!\n";
            clearInputBuffer();
            mode = -1;
            continue;
        }
        clearInputBuffer();

        switch (mode)
        {
        case 1:
            runTestCases();
            break;
        case 2:
            runInteractiveMenu();
            break;
        case 0:
            std::cout << "Thoát chương trình.\n";
            break;
        default:
            std::cout << "  [Lỗi] Lựa chọn không hợp lệ! Vui lòng chọn lại.\n";
            break;
        }
    } while (mode != 0);

    return 0;
}