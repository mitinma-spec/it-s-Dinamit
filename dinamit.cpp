#include <iostream>
#include <string>
#include <sstream>
#include <windows.h>
#include <conio.h>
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
            cout << "Список пуст, удалить ничего нельзя" << endl;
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
            cout << "Список пуст, удалить ничего нельзя" << endl;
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
        cout << "По этому индекску находится число = " << p->znach << endl;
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
                cout << "Индкес числа которое вы ввели = " << i << endl;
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

string readLine(string history[100], int historycount){
    string s, last[14];
    int ukaz = historycount;
    int selected = -1;
    int found = 0;
    string commands[14] = {"push_front", "push_back", "insert", "pop_front", "pop_back", "remove_at", "find", "get", "set", "size", "print", "clear", "help", "exit"};
    while(true){
        int c = _getch();
        if (c != 9){
            selected = -1;
        }
        if (c == 13){
            cout << endl;
            return s;
        } else if (c == 8){
            if (s.size() > 0){
                s.pop_back();
                cout << "\b \b";
            }
        } else if (c == 224){
            c = _getch();
            if (c == 72 && ukaz > 0){
                ukaz -= 1;
                while (s.size() > 0){
                    s.pop_back();
                    cout << "\b \b";
                }
                s = history[ukaz];
                cout << s;
            }
            if (c == 80 && ukaz < historycount){
                ukaz += 1; 
                while (s.size() > 0){
                    s.pop_back();
                    cout << "\b \b";
                }
                if (ukaz == historycount){
                    s = "";
                } else{
                    s = history[ukaz];
                }
                cout << s;
            }
        } else if (c == 9){
            if (selected == -1) {
                found = 0;
                for (int i = 0; i < 14; i++) {
                    if (commands[i].substr(0, s.size()) == s) {
                        last[found] = commands[i];
                        found += 1;
                    }
                }
                if (found > 0){
                    selected = 0;
                }
            } else {
                selected += 1;
                if (selected == found){
                    selected = 0;
                }
            }
            if (selected != -1){
                while(s.size() > 0){
                    s.pop_back();
                    cout << "\b \b";
                }
                s = last[selected];
                cout << s;
            }
        } else if (c >= 32 && c <= 126){
            char ch = c;
            s += ch;
            cout << ch;
            }
    }
}

int main(){
    SetConsoleOutputCP(65001);
    TwoList list;
    int a, b, count, need, ukaz;
    string cmd, stroka, w;
    string history[100];
    int historycount = 0;
    while (true){
        a = 0; b = 0; cmd = ""; count = 0; need = -1;
        cout << "> ";
        stroka =  readLine(history, historycount);
        if (stroka != "" && historycount != 100){
            history[historycount] = stroka;
            historycount += 1;
        }
        istringstream ss(stroka);
        ss >> cmd;
        istringstream tmp(stroka);
        tmp >> w;
        while(tmp >> w){
            count++;
        }

        if (cmd == "pop_front" || cmd == "pop_back" || cmd == "size" || cmd == "empty" || cmd == "print" || cmd == "clear" || cmd == "help" || cmd == "exit"){
            need = 0;
        }
        if (cmd == "push_front" || cmd == "push_back" || cmd == "remove_at" || cmd == "find" || cmd == "get"){
            need = 1;
        }
        if (cmd == "insert" || cmd == "set" ){
            need = 2;
        }
        
        if (need != -1 && count != need){
            cout << "Неверное количество аргументов" << endl;
            continue;
        }

        if (need >= 1){
            ss >> a;
        }

        if (need == 2){
            ss >> b;
        }
        
        if(need >= 1 && ss.fail()){
            cout << "Введено не число"<< endl;
            continue;
        }

        if (cmd == "push_front"){
            list.push_front(a);
            list.print();
        } else if (cmd == "push_back"){
            list.push_back(a);
            list.print();
        } else if (cmd == "pop_front"){
            list.pop_front();
            list.print();
        } else if (cmd == "pop_back"){
            list.pop_back();
            list.print();
        } else if (cmd == "print"){
            list.print();
        }  else if (cmd == "remove_at"){
            list.remove_at(a);
            list.print();
        } else if (cmd == "find"){
            list.find(a);
        } else if (cmd == "get"){
            list.get(a);
        } else if (cmd == "size"){
            cout << "Длина списка = " << list.getsize() << endl;
        } else if (cmd == "clear"){
            list.clear();
            cout << "Список очищен" << endl;
        } else if (cmd == "insert"){
            list.insert(a, b);
            list.print();
        } else if (cmd == "set"){
            list.set(a, b);
            list.print();
        } else if (cmd == ""){
            continue;
        } else if (cmd == "help"){
            cout << "push_front <значение>: добавить значение в начало" << endl;
            cout << "push_back <значение>: добавить значение в конец" << endl;
            cout << "pop_front: удалить первое значение" << endl;
            cout << "pop_back: удалить последнее значение" << endl;
            cout << "insert <индекс> <значение>: вставить на позицию" << endl;
            cout << "remove_at <индекс>: удалить значение по индексу " << endl;
            cout << "find <значение>: найти индекс значения" << endl;
            cout << "get <индекс>: показать элемент по индексу" << endl;
            cout << "set <индекс> <значение>: заменить значение по заданному индексу" << endl;
            cout << "size: размер списка" << endl;
            cout << "print: вывод списка" << endl;
            cout << "clear: очистить список" << endl;
            cout << "help: список команд" << endl;
            cout << "exit: выход" << endl;
        } else if (cmd == "exit"){ 
            break; 
        } else {
            cout << "Такой команды нет, попробуйте еще раз" << endl;
        }
    }
    cout << "Завершение работы программы" << endl;
    return 0; 
}