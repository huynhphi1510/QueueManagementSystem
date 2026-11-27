#pragma once
#include "Khachhang.h"
#include <string>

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
};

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