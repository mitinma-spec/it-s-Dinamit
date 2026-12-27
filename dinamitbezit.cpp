#include <iostream>
#include <string>
#include <sstream>
#include <windows.h>
#include <conio.h>
using namespace std;

int *znach, *nxt, *prv;
int head, tail, razmer, zanal, newuz;

void initList(){
    zanal = 4;
    znach = new int[zanal];
    nxt = new int[zanal];
    prv = new int[zanal];
    head = -1;
    tail = -1;
    razmer = 0;
    newuz = 0;
}

void freeList(){
    delete[] znach;
    delete[] nxt;
    delete[] prv;
}

void grow(){
    int newZanal = zanal * 2;
    int* newZnach = new int[newZanal];
    int* newNxt = new int[newZanal];
    int* newPrv = new int[newZanal];
    for (int i = 0; i < newuz; i++){
        newZnach[i] = znach[i];
        newNxt[i] = nxt[i];
        newPrv[i] = prv[i];
    }
    delete[] znach;
    delete[] nxt;
    delete[] prv;
    znach = newZnach;
    nxt = newNxt;
    prv = newPrv;
    zanal = newZanal;
}

int newCell(int x){
    if (newuz == zanal){
        grow();
    }
    int p = newuz;
    znach[p] = x;
    newuz += 1;
    return p;
}

int getNode(int index){
    if (index < 1 || index > razmer){
        return -1;
    }
    int cur = head;
    for (int i = 1; i < index; i++){
        cur = nxt[cur];
    }
    return cur;
}

void push_front(int x){
    int p = newCell(x);
    prv[p] = -1;
    if (head == -1){
        head = p;
        tail = p;
        nxt[p] = -1;
    } else {
        prv[head] = p;
        nxt[p] = head;
        head = p;
    }
    razmer += 1;
}

void push_back(int x){
    int p = newCell(x);
    nxt[p] = -1;
    if (head == -1){
        head = p;
        tail = p;
        prv[p] = -1;
    } else {
        nxt[tail] = p;
        prv[p] = tail;
        tail = p;
    }
    razmer += 1;
}

void pop_front(){
    if (razmer == 0){
        cout << "Список пуст, удалить ничего нельзя" << endl;
        return;
    }
    if (razmer == 1){
        head = -1;
        tail = -1;
    } else {
        head = nxt[head];
        prv[head] = -1;
    }
    razmer -= 1;
}

void pop_back(){
    if (razmer == 0){
        cout << "Список пуст, удалить ничего нельзя" << endl;
        return;
    }
    if (razmer == 1){
        head = -1;
        tail = -1;
    } else {
        tail = prv[tail];
        nxt[tail] = -1;
    }
    razmer -= 1;
}

void print(){
    if (head == -1){
        cout << "empty" << endl;
        return;
    }
    int cur = head;
    while (cur != -1){
        cout << "[" << znach[cur] << "]";
        if (cur != tail){
            cout << " <-> ";
        }
        cur = nxt[cur];
    }
    cout << endl;
}

void clear(){
    head = -1;
    tail = -1;
    razmer = 0;
    newuz = 0;
}

void get(int index){
    int p = getNode(index);
    if (p == -1){
        cout << "Ошибка, элемента по текущему индексу нет" << endl;
        return;
    }
    cout << "По этому индексу находится число = " << znach[p] << endl;
}

void set(int index, int x){
    int p = getNode(index);
    if (p == -1){
        cout << "Ошибка, невозможно поменять значение несуществующего узла" << endl;
        return;
    }
    znach[p] = x;
}

void insert(int index, int x){
    if (index < 1 || index > razmer + 1){
        cout << "По такому индексу невозможно вставить число" << endl;
        return;
    }
    if (index == 1){
        push_front(x);
        return;
    }
    if (index == razmer + 1){
        push_back(x);
        return;
    }
    int cur = getNode(index);
    int p = newCell(x);
    int pre = prv[cur];
    nxt[p] = cur;
    prv[p] = pre;
    prv[cur] = p;
    nxt[pre] = p;
    razmer += 1;
}

void remove_at(int index){
    if (index < 1 || index > razmer){
        cout << "Элементов по таким индексам нет, поэтому их нельзя удалить" << endl;
        return;
    }
    if (index == razmer){
        pop_back();
        return;
    }
    if (index == 1){
        pop_front();
        return;
    }
    int cur = getNode(index);
    int nex = nxt[cur];
    int pre = prv[cur];
    prv[nex] = pre;
    nxt[pre] = nex;
    razmer -= 1;
}

void find(int x){
    int cur = head;
    int i = 1;
    while (cur != -1){
        if (znach[cur] == x){
            cout << "Индекс числа, которое вы ввели = " << i << endl;
            return;
        }
        i += 1;
        cur = nxt[cur];
    }
    cout << "Такого числа нет в списке" << endl;
}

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
    initList();
    int a, b, count, need;
    string cmd, stroka, w;
    string history[100];
    int historycount = 0;
    while (true){
        a = 0; b = 0; cmd = ""; count = 0; need = -1;
        cout << "> ";
        stroka = readLine(history, historycount);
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

        if (cmd == "pop_front" || cmd == "pop_back" || cmd == "size" || cmd == "print" || cmd == "clear" || cmd == "help" || cmd == "exit"){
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
            push_front(a);
            print();
        } else if (cmd == "push_back"){
            push_back(a);
            print();
        } else if (cmd == "pop_front"){
            pop_front();
            print();
        } else if (cmd == "pop_back"){
            pop_back();
            print();
        } else if (cmd == "print"){
            print();
        } else if (cmd == "remove_at"){
            remove_at(a);
            print();
        } else if (cmd == "find"){
            find(a);
        } else if (cmd == "get"){
            get(a);
        } else if (cmd == "size"){
            cout << "Длина списка = " << razmer << endl;
        } else if (cmd == "clear"){
            clear();
            cout << "Список очищен" << endl;
        } else if (cmd == "insert"){
            insert(a, b);
            print();
        } else if (cmd == "set"){
            set(a, b);
            print();
        } else if (cmd == ""){
            continue;
        } else if (cmd == "help"){
            cout << "push_front <значение>: добавить значение в начало" << endl;
            cout << "push_back <значение>: добавить значение в конец" << endl;
            cout << "pop_front: удалить первое значение" << endl;
            cout << "pop_back: удалить последнее значение" << endl;
            cout << "insert <индекс> <значение>: вставить на позицию" << endl;
            cout << "remove_at <индекс>: удалить значение по индексу" << endl;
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
    freeList();
    cout << "Завершение работы программы" << endl;
    return 0;
}