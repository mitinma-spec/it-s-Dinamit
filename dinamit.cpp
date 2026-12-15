#include <iostream>
using namespace std;
struct Node {
    Node* prev;
    Node* next;
    int znach;
};

class TwoList{
private:
    Node* head;
    Node* tail;
    int size;
public:
    TwoList(){
        head = nullptr;
        tail = nullptr;
        size = 0;
    }

    void push_back(int x){
        Node* p = new Node;
        p->znach = x;
        p->next = nullptr;
        if (head == nullptr){
            head = p;
            tail = p;
            p->prev = nullptr;
        }else{
            tail->next = p;
            p->prev = tail;
            tail = p;
        }
        size += 1;
    }
};
