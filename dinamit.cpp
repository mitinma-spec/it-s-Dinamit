#include <iostream>
#include <windows.h>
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
    Node* getNode(int index){
        if (index < 1 || index > size){
            return nullptr;
        }
        Node* cur = head;
        for (int i = 1; i < index; i++){
            cur = cur->next;
        }
        return cur;
    }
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

    void get(int index){
        Node* p = getNode(index);
        if (p == nullptr){
            cout << "Ошибка, элемента по текущему адресу нет" << endl;
            return;
        }
        cout << p->znach << endl;
    }

    void set(int index, int x){
        Node* p = getNode(index);
        if (p == nullptr){
            cout << "Ошибка, невозможно поменять значение несуществующего узла" << endl;
            return;
        }
        p->znach = x;
    }

    void insert(int index, int x){
        if (index < 1 || index > size + 1){
            cout << "По такому индексу невозможно вставить число" << endl;
            return;
        }
        if (index == 1){
            push_front(x);
            return;
        }
        if (index == size + 1){
            push_back(x);
            return;
        }
        Node* cur = getNode(index);
        Node* p = new Node;
        Node* pre = cur->prev;
        p->znach = x;
        p->next = cur;
        p->prev = cur->prev;
        cur->prev = p;
        pre->next = p;
        size += 1;
    }

    void remove_at(int index){
        if (index < 1 ||  index > size){
            cout << "Элементов по таким индексам нет, поэтому их нельзя удалить" << endl;
            return;
        }
        if (index == size){
            pop_back();
            return;
        }
        if (index == 1){
            pop_front();
            return;
        }
        Node* cur = getNode(index);
        Node* nex = cur->next;
        Node* pre = cur->prev;
        delete cur;
        nex->prev = pre;
        pre->next = nex;
        size -= 1;
    }

    void find(int x){
        Node* cur = head;
        int i = 1;
        while (cur != nullptr){
            if (cur->znach == x){
                cout << "Индкес числа которое вы ищите = " << i << endl;
                return;
            }
            i += 1;
            cur = cur->next;
        }
        cout << "Такого числа нет в списке" << endl;
    }

    ~TwoList() {
        clear();
    }
};

int main(){
    SetConsoleOutputCP(65001);
    TwoList list;
    list.push_front(5);
    list.push_back(8);
    list.push_front(2);
    list.print();
    list.find(5);
    list.get(0);
    list.set(6, 7);
    list.print();
    list.insert(1, 9);
    list.print();
    list.remove_at(3);
    list.print();
    list.find(8);
    list.find(10);
/*     list.print();
    list.clear();
    list.print();
    list.push_front(2);
    list.print(); 
    cout << list.getsize() << endl; */
    return 0; 
}