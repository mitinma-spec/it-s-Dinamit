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
};
