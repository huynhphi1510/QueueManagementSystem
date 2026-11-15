#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// 1. Khai báo struct Khách hàng
struct KhachHang {
    int stt;
    string tenKhachHang;
    string mucDich;
};

// 2. Khai báo Node cho Hàng đợi (Queue dùng Danh sách liên kết)
struct Node {
    KhachHang data;
    Node* next;
};

// 3. Khai báo cấu trúc Queue (Hàng đợi)
struct Queue {
    Node* front; // Đầu hàng đợi (người được gọi trước)
    Node* rear;  // Cuối hàng đợi (người mới lấy số vào)

    // Khởi tạo Queue rỗng
    void init() {
        front = NULL;
        rear = NULL;
    }

    // Kiểm tra Queue có trống không
    bool isEmpty() {
        return (front == NULL);
    }

    // Thêm khách hàng vào cuối hàng đợi (Enqueue / Push)
    void enqueue(KhachHang kh) {
        Node* newNode = new Node();
        newNode->data = kh;
        newNode->next = NULL;

        if (isEmpty()) {
            front = rear = newNode;
        } else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    // Lấy khách hàng ra khỏi hàng đợi khi gọi cửa (Dequeue / Pop)
    void dequeue() {
        if (isEmpty()) {
            cout << "Hang doi dang trong!\n";
            return;
        }
        Node* temp = front;
        front = front->next;
        if (front == NULL) {
            rear = NULL;
        }
        delete temp;
    }

    // Xem thông tin khách hàng ở đầu hàng đợi
    KhachHang getFront() {
        return front->data;
    }

    // Hiển thị toàn bộ danh sách khách hàng đang chờ trong hàng đợi
    void display() {
        if (isEmpty()) {
            cout << "Hàng đợi chờ khám hiện tại đang trống!\n";
            return;
        }
        Node* temp = front;
        cout << "---------------------------------------------------------\n";
        cout << " STT\t| Ho va Ten Khach Hang\t\t| Muc Dich Kham\n";
        cout << "---------------------------------------------------------\n";
        while (temp != NULL) {
            cout << " " << temp->data.stt << "\t| " << temp->data.tenKhachHang << "\t\t| " << temp->data.mucDich << "\n";
            temp = temp->next;
        }
        cout << "---------------------------------------------------------\n";
    }
};

int main() {
    // Thiết lập tiếng Việt và random seed
    srand(time(0));

    // Khởi tạo danh sách các Họ và Mục đích khám theo yêu cầu
    string ho[6] = {"Nguyen", "Tran", "Dinh", "Ta", "Cao", "Le"};
    string tenDemVaTen[5] = {"Van An", "Thi Bich", "Huu Cuong", "Thi Dung", "Duc Em"};
    string mucDichKham[3] = {"Tieu chay", "Huyet ap", "Ung thu"};

    // Khởi tạo hàng đợi chứa 200 khách hàng
    Queue q;
    q.init();

    // Vòng lặp tự động tạo ra 200 khách hàng
    for (int i = 1; i <= 200; i++) {
        KhachHang kh;
        kh.stt = i;
        
        // Ngẫu nhiên chọn Họ và Tên
        string ngauNhienHo = ho[rand() % 6];
        string ngauNhienTen = tenDemVaTen[rand() % 5];
        kh.tenKhachHang = ngauNhienHo + " " + ngauNhienTen;

        // Ngẫu nhiên chọn Mục đích khám bệnh (Tiêu chảy, Huyet ap, Ung thư)
        kh.mucDich = mucDichKham[rand() % 3];

        // Đẩy vào hàng đợi
        q.enqueue(kh);
    }

    cout << "=== DA TAO THANH CONG 200 KHACH HANG VAO HANG DOI (QUEUE) ===\n\n";

    // Hiển thị thử danh sách 200 khách hàng trong hàng đợi
    q.display();

    // Thử nghiệm gọi 2 khách hàng đầu tiên vào khám (mô phỏng nghiệp vụ)
    cout << "\n--- MO PHONG NHAN VIEN GỌI KHACH VAO KHAM ---\n";
    if (!q.isEmpty()) {
        KhachHang kh1 = q.getFront();
        cout << "Goi khach dau tien vao: STT " << kh1.stt << " - " << kh1.tenKhachHang << " (" << kh1.mucDich << ")\n";
        q.dequeue(); // Xóa khách vừa gọi khỏi hàng đợi
    }

    if (!q.isEmpty()) {
        KhachHang kh2 = q.getFront();
        cout << "Goi khach tiep theo vao: STT " << kh2.stt << " - " << kh2.tenKhachHang << " (" << kh2.mucDich << ")\n";
        q.dequeue(); 
    }

    return 0;
}