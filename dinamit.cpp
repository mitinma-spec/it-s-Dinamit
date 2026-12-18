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

    void push_front(int x){
        Node* p = new Node;
        p->znach = x;
        p->prev = nullptr;
        if (head == nullptr){
            head = p;
            tail = p;
            p-> next = nullptr;
        }else{
            head->prev = p;
            p->next = head;
            head = p;
        }
        size += 1;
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

    void pop_front(){
        if (size == 0){
            return;
        }
        if (size == 1){
            Node* p = head;
            delete p;
            head = nullptr;
            tail = nullptr;
        } else{
            Node* p = head;
            head = head->next;
            delete p;
            head->prev = nullptr;
        }
        size -= 1;
    }

    void pop_back(){
        if (size == 0){
            return;
        }
        if (size == 1){
            Node* p = tail;
            delete p;
            head = nullptr;
            tail = nullptr;
        } else{
            Node* p = tail;
            tail = tail->prev;
            delete p;
            tail->next = nullptr;
        }
        size -= 1;
    }

    void print(){
        if ((head == nullptr) && (tail == nullptr)){
            cout << "empty" << endl;
            return;
        }
        Node* cur = head;
        while(cur != nullptr){
            cout << "[" << cur->znach << "]";
            if (cur != tail){
                cout << " <-> ";
            }
            cur = cur->next;
        }
        cout << endl;
    }

    void clear(){
        while(size > 0){
            Node* cur = head;
            head = head->next;
            delete cur;
            size -= 1;
        }
        tail = nullptr;
    }

    int getsize(){
        return size;
    }

    bool itEmpty(){
        return size == 0;
    }
};

int main(){
    TwoList list;
    list.push_front(5); 
    list.push_back(8);
    list.push_front(2);
    list.print();
    cout << list.getsize() << endl;
    cout << list.itEmpty() << endl;
    list.pop_back();
    list.print();
    cout << list.getsize() << endl;
    cout << list.itEmpty() << endl;
    return 0; 
}