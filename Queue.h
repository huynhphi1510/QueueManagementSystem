#pragma once
#include <iostream>
#include "Khachhang.h"

struct Node
{
    KhachHang data;
    Node *next;
};

struct Queue
{
    Node *frontNode;
    Node *rearNode;
    int count;

    Queue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    // --- Các hàm nguyên bản từ báo cáo & main_2.cpp ---
    void init()
    {
        frontNode = nullptr;
        rearNode = nullptr;
        count = 0;
    }

    bool isEmpty() const
    {
        return (frontNode == nullptr);
    }

    void enqueue(KhachHang kh)
    {
        Node *newNode = new Node();
        newNode->data = kh;
        newNode->next = nullptr;

        if (isEmpty())
        {
            frontNode = rearNode = newNode;
        }
        else
        {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
    }

    void dequeue()
    {
        if (isEmpty())
        {
            std::cout << "Hang doi dang trong!\n";
            return;
        }
        Node *temp = frontNode;
        frontNode = frontNode->next;
        if (frontNode == nullptr)
        {
            rearNode = nullptr;
        }
        delete temp;
        count--;
    }

    KhachHang getFront() const
    {
        return frontNode->data;
    }

    void display() const
    {
        if (isEmpty())
        {
            std::cout << "Hàng đợi chờ hiện tại đang trống!\n";
            return;
        }
        Node *temp = frontNode;
        std::cout << "---------------------------------------------------------\n";
        std::cout << " STT\t| Ho va Ten Khach Hang\t\t| Muc Dich\n";
        std::cout << "---------------------------------------------------------\n";
        while (temp != nullptr)
        {
            std::cout << " " << temp->data.stt << "\t| " << temp->data.tenKhach
                      << "\t\t| " << temp->data.mucDich << "\n";
            temp = temp->next;
        }
        std::cout << "---------------------------------------------------------\n";
    }
};

// --- Các hàm từ MD5.cpp ---
inline bool isEmpty(const Queue &q)
{
    return q.frontNode == nullptr;
}

inline void push(Queue &q, const KhachHang &kh)
{
    Node *newNode = new Node{kh, nullptr};
    if (isEmpty(q))
    {
        q.frontNode = q.rearNode = newNode;
    }
    else
    {
        q.rearNode->next = newNode;
        q.rearNode = newNode;
    }
    q.count++;
}

inline bool pop(Queue &q, KhachHang &outKh)
{
    if (isEmpty(q))
        return false;
    Node *temp = q.frontNode;
    outKh = temp->data;
    q.frontNode = q.frontNode->next;
    if (q.frontNode == nullptr)
    {
        q.rearNode = nullptr;
    }
    delete temp;
    q.count--;
    return true;
}

inline bool front(const Queue &q, KhachHang &outKh)
{
    if (isEmpty(q))
        return false;
    outKh = q.frontNode->data;
    return true;
}

inline void destroyQueue(Queue &q)
{
    KhachHang dummy;
    while (pop(q, dummy))
    {
    }
}