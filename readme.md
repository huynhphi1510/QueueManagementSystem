# Hệ thống quản lý xếp hàng & cửa thủ tục tự động

Đây là đồ án môn **Cấu trúc dữ liệu và giải thuật**, mô phỏng quy trình cấp số thứ tự, điều phối hàng đợi và phục vụ khách hàng tại các quầy giao dịch hành chính/dịch vụ.

Chương trình được viết bằng **C++17** (ứng dụng cấu trúc dữ liệu **Danh sách liên kết đơn - Queue FIFO** và thuật toán **Tìm kiếm nhị phân - Binary Search**), chạy trên môi trường Console Windows với hỗ trợ hiển thị tiếng Việt chuẩn UTF-8. Nhóm sử dụng **VS Code** để lập trình và biên dịch dự án.

## Chương trình làm gì?

Chương trình mô phỏng toàn bộ vòng đời giao dịch của khách hàng tại các cửa thủ tục từ lúc lấy số đến khi hoàn tất phục vụ:

* **Khách hàng lấy số thứ tự:** Kiểm tra tính hợp lệ của thông tin (họ tên, số điện thoại), cấp số tự động (từ `001` đến `999`), in phiếu hẹn kèm thời gian thực và số người đang chờ phía trước.
* **Nhân viên gọi khách:** Lấy khách hàng đầu tiên ra khỏi hàng đợi (`pop` FIFO) tại quầy đang mở và hiển thị thông báo mời giao dịch.
* **Màn hình hiển thị chờ:** Cập nhật trực quan trạng thái từng quầy, khách hàng kế tiếp hoặc chuỗi các số thứ tự sắp được gọi.
* **Quản lý cửa thủ tục:** Xem danh sách toàn bộ quầy, tìm kiếm nhanh thông tin quầy theo mã (`C01`, `C02`,...) bằng thuật toán Binary Search, thêm cửa thủ tục mới (`addOfficeWindow`), sửa thông tin cửa (`updateOfficeWindow`) và cập nhật trạng thái hoạt động (*Đang mở*, *Tạm đóng*, *Đang bảo trì*).
* **Kiểm thử tự động:** Hỗ trợ chạy bộ test cases tích hợp sẵn để kiểm tra tính đúng đắn của các nghiệp vụ và giải phóng bộ nhớ.

## Chuẩn bị môi trường

| Công cụ | Phiên bản / Yêu cầu |
| --- | --- |
| Ngôn ngữ | C++17 trở lên |
| Trình biên dịch | MinGW-w64 (`g++` hỗ trợ C++17) |
| Hệ điều hành | Windows (sử dụng thư viện `<windows.h>` để cấu hình UTF-8) |
| Trình soạn thảo | VS Code (cài đặt extension **C/C++** của Microsoft) |

## Mở dự án trong VS Code

Giải nén thư mục dự án vào máy tính, mở **VS Code**, chọn **File > Open Folder...** (hoặc nhấn tổ hợp phím `Ctrl + K Ctrl + O`) và trỏ đến thư mục chứa file `main.cpp`.

## Build và chạy

Đóng cửa sổ console cũ nếu chương trình đang chạy. Tùy vào việc đây là lần đầu hay các lần sử dụng tiếp theo, thực hiện theo hướng dẫn dưới đây:

### Lần đầu (Build để tạo file chạy)

1. Trong VS Code, mở terminal tích hợp bằng cách chọn **Terminal > New Terminal** (hoặc nhấn `Ctrl + \``).
2. Chạy lệnh sau để biên dịch từ `main.cpp` và tạo file thực thi `QueueManagementSystem`:

```bash
g++ -std=c++17 main.cpp -o QueueManagementSystem
```

*(Lưu ý: Do các module được tổ chức theo mô hình header-included với `#pragma once`, chỉ cần biên dịch trực tiếp `main.cpp` mà không cần liệt kê các file `.cpp` phụ).*

3. Sau khi build thành công, chạy chương trình bằng lệnh:

```bash
./QueueManagementSystem
```

### Các lần sau

* **Sử dụng bình thường:** Vào thư mục dự án và chạy file thực thi vừa tạo (hoặc bấm đúp `QueueManagementSystem.exe` trên Windows) để mở chương trình lên dùng ngay mà không cần mở lại VS Code.
* **Nếu có chỉnh sửa mã nguồn (`.h` hoặc `.cpp`):** Đóng cửa sổ chương trình đang mở (nếu có), mở Terminal trong VS Code và chạy lại 2 lệnh bên dưới để cập nhật bản chạy mới:

```bash
g++ -std=c++17 main.cpp -o QueueManagementSystem
./QueueManagementSystem
```

### Lưu ý hiển thị tiếng Việt

Chương trình đã tích hợp sẵn `SetConsoleOutputCP(CP_UTF8)` và `SetConsoleCP(CP_UTF8)` (thông qua `thietLapUTF8Console()` / `main.cpp`). Để tránh lỗi font chữ:

* Đảm bảo toàn bộ các file mã nguồn (`.h`, `.cpp`) được lưu dưới định dạng **UTF-8**.
* Sử dụng Windows Terminal hoặc Command Prompt/PowerShell với font hỗ trợ Unicode (như *Consolas* hoặc *Cascadia Code*).

## Sử dụng chương trình

Khi khởi chạy chương trình, màn hình chính cung cấp 2 chế độ làm việc:

1. **Chế độ 1 – Chạy bộ test cases tự động (`runTestCases`):**
   * Tự động kiểm tra các kịch bản cốt lõi: các hàm `Queue` nguyên bản, tìm kiếm cửa bằng Binary Search, cấp số cho cửa mở/từ chối cửa đóng, gọi khách theo nguyên tắc FIFO và thu hồi bộ nhớ Heap.
   * Kết quả từng bước được xác nhận thông qua `assert` và in trạng thái `[PASS]`.
2. **Chế độ 2 – Chạy menu tương tác (`runInteractiveMenu`):**
   * **Phím 1 (Khách hàng):** Nhập họ tên, số điện thoại (9–11 chữ số) và chọn quầy đang mở để nhận phiếu số thứ tự.
   * **Phím 2 (Nhân viên):** Nhập mã cửa (ví dụ `C01`) để gọi khách hàng kế tiếp vào quầy.
   * **Phím 3 (Màn hình chờ):** Hiển thị bảng tổng hợp trạng thái và số thứ tự chuẩn bị gọi tại tất cả các quầy.
   * **Phím 4 (Danh sách & Tìm kiếm):** Xem bảng thống kê số người đang chờ ở từng quầy và tra cứu chi tiết một quầy cụ thể theo mã.
   * **Phím 5 (Cập nhật trạng thái):** Chuyển đổi trạng thái hoạt động của quầy giữa *Đang mở*, *Tạm đóng* và *Đang bảo trì*.
   * **Phím 6 (Thêm cửa thủ tục):** Gọi `addOfficeWindow` để thêm cửa thủ tục mới vào danh sách vẫn giữ nguyên thứ tự sắp xếp.
   * **Phím 7 (Sửa thông tin cửa):** Gọi `updateOfficeWindow` để chỉnh sửa tên quầy và trạng thái của cửa thủ tục theo mã cửa.
   * **Phím 0 (Thoát):** Giải phóng toàn bộ các node trong hàng đợi trên vùng nhớ Heap trước khi đóng ứng dụng.

## Dữ liệu khởi tạo mặc định

Khi chương trình bắt đầu, hệ thống tự động khởi tạo danh sách 3 cửa thủ tục và sắp xếp tăng dần theo `office_id` để phục vụ tìm kiếm nhị phân:

| Mã cửa (`office_id`) | Tên quầy / Phòng ban (`counter_name`) | Trạng thái mặc định |
| --- | --- | --- |
| `C01` | Tiếp nhận hồ sơ và đăng ký | Đang mở |
| `C02` | Thu phí & Thanh toán | Đang mở |
| `C03` | Trả kết quả và tư vấn | Tạm đóng |

* Hệ thống đánh số thứ tự tự động bắt đầu từ `001` (xoay vòng sau `999`).
* Chỉ những cửa có trạng thái `"Đang mở"` mới cho phép khách hàng lấy số và nhân viên gọi khách.

## Cấu trúc dự án

| File | Nội dung & Vai trò |
| --- | --- |
| `main.cpp` | Điểm khởi chạy chương trình, thiết lập UTF-8 console và điều hướng giữa chế độ Test Case và Menu tương tác |
| `Khachhang.h` | Định nghĩa cấu trúc dữ liệu `KhachHang` (số thứ tự, họ tên, số điện thoại, mục đích giao dịch, thời gian lấy số) |
| `Queue.h` | Cài đặt cấu trúc hàng đợi FIFO bằng danh sách liên kết đơn (`Node`, `Queue`) cùng các thao tác `push`, `pop`, `front`, `isEmpty`, `destroyQueue` và các hàm gốc `init`, `enqueue`, `dequeue`, `getFront`, `display` |
| `Cuathutuc.h` | Định nghĩa cấu trúc `Cuathutuc` (tích hợp `Queue` riêng cho từng quầy), hàm so sánh, tìm kiếm nhị phân `binarySearchByOfficeId`, thêm cửa `addOfficeWindow` và sửa cửa `updateOfficeWindow` |
| `Khachhanglayso.cpp` | Namespace `md_layso` xử lý kiểm tra dữ liệu đầu vào (tên, SĐT), cấp phát số thứ tự, in phiếu hẹn và quản lý cấu trúc phiếu/hàng đợi |
| `Goikhach.cpp` | Namespace `md_goikhach` xử lý nghiệp vụ gọi khách theo mã cửa và hiển thị danh sách hàng chờ chi tiết |
| `Giaodien.cpp` | Quản lý giao diện console, cấu hình UTF-8, menu tương tác (bao gồm thêm/sửa cửa thủ tục), kiểm tra nhập liệu an toàn, cập nhật trạng thái quầy và bộ `runTestCases()` |

## Lưu ý

* **Quản lý bộ nhớ:** Hàng đợi sử dụng cấp phát động (`new`/`delete`). Luôn thoát chương trình bằng tùy chọn **0** trong menu để hàm `destroyQueue` thu hồi sạch bộ nhớ Heap, tránh rò rỉ bộ nhớ (memory leak).
* **Quy tắc tìm kiếm:** Thuật toán `binarySearchByOfficeId` yêu cầu danh sách `dsCua` luôn được sắp xếp theo `office_id`. Khi dùng `addOfficeWindow` hoặc bổ sung cửa mới, cần giữ đúng thứ tự tăng dần theo `office_id`.
* **Không đưa file thực thi lên Git:** Không commit các file biên dịch (`.exe`, `.o`, file thực thi không đuôi) lên kho lưu trữ chung.