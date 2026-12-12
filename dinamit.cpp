#include <iostream>
using namespace std;
int a, b;
int *p, *p1;

void menim(int *p, int *p1){
    int t;
    t = *p;
    *p = *p1;
    *p1 = t;
}
int main(){
    cin  >> a >> b;
    cout << "a = " << a  << " b = " << b <<endl;
    menim(&a, &b);
    cout << "a = " << a << " b = " << b <<endl;
    return 0;
}