#include <iostream>
#include <string>
#include <iomanip>
#include <ctime>
#include <cstdlib>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

const int NUM_PURPOSES      = 4;    
const int MAX_TICKET_NUMBER = 999;  
const int MAX_QUEUE_SIZE    = 50;   


struct Purpose {                
    int    id;
    string name;
};

const Purpose PURPOSES[NUM_PURPOSES] = {
    {1, "Nop ho so"},
    {2, "Nhan ket qua"},
    {3, "Tra cuu - Tu van"},
    {4, "Thanh toan le phi"}
};

struct Ticket {                  
    int    number;               
    string customer_name;        
    string phone;                
    int    purpose_id;           
    string issued_time;          
};

typedef Ticket Item;             

struct Node {                    
    Item  data;
    Node* next;
};

struct Queue {                   
    Node* front;                 
    Node* rear;                  
    int   size;                  
};

struct TicketSystem {            
    Queue queues[NUM_PURPOSES];  
    int   lastNumber;            
};

void init(Queue& q) {
    q.front = nullptr;
    q.rear  = nullptr;
    q.size  = 0;
}

bool isEmpty(Queue& q) {
    return q.front == nullptr;
}

void enqueue(Queue& q, Item val) {
    Node* newNode = new Node;
    newNode->data = val;
    newNode->next = nullptr;
    if (isEmpty(q))
        q.front = newNode;           
    else
        q.rear->next = newNode;      
    q.rear = newNode;                
    q.size++;
}

bool dequeue(Queue& q, Item& out) {
    if (isEmpty(q))
        return false;
    Node* tmp = q.front;
    out = tmp->data;
    q.front = q.front->next;
    if (q.front == nullptr)          
        q.rear = nullptr;
    delete tmp;
    q.size--;
    return true;
}

bool front(Queue& q, Item& out) {
    if (isEmpty(q))
        return false;
    out = q.front->data;
    return true;
}

void destroy(Queue& q) {
    Item tmp;
    while (dequeue(q, tmp)) { }
}

void initSystem(TicketSystem& sys) {
    for (int i = 0; i < NUM_PURPOSES; i++)
        init(sys.queues[i]);
    sys.lastNumber = 0;
}

void destroySystem(TicketSystem& sys) {
    for (int i = 0; i < NUM_PURPOSES; i++)
        destroy(sys.queues[i]);
}

string trim(const string& s) {
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

bool isValidName(const string& name) {
    string s = trim(name);
    return !s.empty() && s.size() <= 50;
}

bool isValidPhone(const string& phone) {
    if (phone.size() < 9 || phone.size() > 11)
        return false;
    for (size_t i = 0; i < phone.size(); i++)
        if (!isdigit((unsigned char)phone[i]))
            return false;
    return true;
}

bool isValidPurpose(int purposeId) {
    return purposeId >= 1 && purposeId <= NUM_PURPOSES;
}

bool canIssueTicket(TicketSystem& sys, int purposeId) {
    return sys.queues[purposeId - 1].size < MAX_QUEUE_SIZE;
}

string getCurrentTime() {
    time_t now = time(nullptr);
    char buf[32];
    strftime(buf, sizeof(buf), "%H:%M:%S %d/%m/%Y", localtime(&now));
    return string(buf);
}

int generateTicketNumber(TicketSystem& sys) {
    sys.lastNumber = (sys.lastNumber % MAX_TICKET_NUMBER) + 1;
    return sys.lastNumber;
}

int issueTicket(TicketSystem& sys, const string& name, const string& phone,
                int purposeId, Ticket& out) {
    if (!isValidName(name))          return 1;
    if (!isValidPhone(phone))        return 2;
    if (!isValidPurpose(purposeId))  return 3;
    if (!canIssueTicket(sys, purposeId)) return 4;

    out.number        = generateTicketNumber(sys);
    out.customer_name = trim(name);
    out.phone         = phone;
    out.purpose_id    = purposeId;
    out.issued_time   = getCurrentTime();

    enqueue(sys.queues[purposeId - 1], out);
    return 0;
}

void printTicket(const Ticket& t, int waitingAhead) {
    cout << "\n+==========================================+\n";
    cout << "|             PHIEU SO THU TU              |\n";
    cout << "+==========================================+\n";
    cout << "  So thu tu    : " << setw(3) << setfill('0') << t.number
         << setfill(' ') << "\n";
    cout << "  Khach hang   : " << t.customer_name << "\n";
    cout << "  So dien thoai: " << t.phone << "\n";
    cout << "  Muc dich     : " << PURPOSES[t.purpose_id - 1].name << "\n";
    cout << "  Thoi gian    : " << t.issued_time << "\n";
    cout << "  Truoc ban    : " << waitingAhead << " nguoi dang cho\n";
    cout << "+==========================================+\n";
}

int readInt(const string& prompt) {
    cout << prompt;
    string line;
    getline(cin, line);
    line = trim(line);
    if (line.empty() || line.size() > 6) return -1;
    for (size_t i = 0; i < line.size(); i++)
        if (!isdigit((unsigned char)line[i])) return -1;
    return atoi(line.c_str());
}

void printPurposeMenu() {
    cout << "\n--- CHON MUC DICH GIAO DICH ---\n";
    for (int i = 0; i < NUM_PURPOSES; i++)
        cout << "  " << PURPOSES[i].id << ". " << PURPOSES[i].name << "\n";
}

void khachHangLaySo(TicketSystem& sys) {
    string name, phone;

    do {                                           
        cout << "Ho va ten: ";
        getline(cin, name);
        if (!isValidName(name))
            cout << "  [!] Ten khong hop le (khong de trong, toi da 50 ky tu).\n";
    } while (!isValidName(name));

    do {                                           
        cout << "So dien thoai (9-11 chu so): ";
        getline(cin, phone);
        phone = trim(phone);
        if (!isValidPhone(phone))
            cout << "  [!] So dien thoai khong hop le.\n";
    } while (!isValidPhone(phone));

    int purposeId;
    printPurposeMenu();
    do {                                           
        purposeId = readInt("Chon muc dich (1-" + to_string(NUM_PURPOSES) + "): ");
        if (!isValidPurpose(purposeId))
            cout << "  [!] Muc dich khong hop le.\n";
    } while (!isValidPurpose(purposeId));

    int waitingAhead = sys.queues[purposeId - 1].size;  
    Ticket t;
    int result = issueTicket(sys, name, phone, purposeId, t);

    if (result == 0)
        printTicket(t, waitingAhead);
    else if (result == 4)
        cout << "\n[!] Hang doi \"" << PURPOSES[purposeId - 1].name
             << "\" da day, vui long quay lai sau.\n";
    else
        cout << "\n[!] Khong the cap so (ma loi " << result << ").\n";
}

void showQueueStatus(TicketSystem& sys) {
    cout << "\n--- TINH TRANG CAC HANG DOI ---\n";
    for (int i = 0; i < NUM_PURPOSES; i++) {
        Queue& q = sys.queues[i];
        cout << "  [" << PURPOSES[i].id << "] " << left << setw(20)
             << PURPOSES[i].name << right << " | dang cho: " << q.size;
        Ticket t;
        if (front(q, t))
            cout << " | so tiep theo: " << setw(3) << setfill('0') << t.number
                 << setfill(' ') << " (" << t.customer_name << ")";
        cout << "\n";
    }
}

void goiSoTiepTheo(TicketSystem& sys) {            
    int purposeId = readInt("Goi so o muc dich nao (1-" + to_string(NUM_PURPOSES) + "): ");
    if (!isValidPurpose(purposeId)) { cout << "  [!] Muc dich khong hop le.\n"; return; }
    Ticket t;
    if (dequeue(sys.queues[purposeId - 1], t))
        cout << "  Moi so " << setw(3) << setfill('0') << t.number << setfill(' ')
             << " - " << t.customer_name << " den quay.\n";
    else
        cout << "  Hang doi rong.\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);                   
#endif
    TicketSystem sys;
    initSystem(sys);

    int choice;
    do {
        cout << "\n========== HE THONG LAY SO THU TU ==========\n";
        cout << "  1. Lay so thu tu\n";
        cout << "  2. Xem tinh trang hang doi\n";
        cout << "  3. Goi so tiep theo (kiem thu)\n";
        cout << "  0. Thoat\n";
        choice = readInt("Chon chuc nang: ");
        switch (choice) {
            case 1: khachHangLaySo(sys);  break;
            case 2: showQueueStatus(sys); break;
            case 3: goiSoTiepTheo(sys);   break;
            case 0: cout << "Tam biet!\n"; break;
            default: cout << "  [!] Lua chon khong hop le.\n";
        }
    } while (choice != 0);

    destroySystem(sys);                            
    return 0;
}
