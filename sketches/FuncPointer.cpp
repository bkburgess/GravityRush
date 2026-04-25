#include <iostream>

using std::cout;

int fun1() {
    return 0;
}
// int (*fun2)() {
//     // Cannot define a function inside a function this way
//     // int fun2_1 () {
//     //     return 1;
//     // }
//     struct {int operator()() {}} fun2_1;
//     // int (*f)() = function;
//     return fun2_1;
// }
int (*fun3)() {
    struct {int operator()() {}} fun3_1;
    return fun3_1;
}
int main() {
    int (*fptr)() = fun1;
    (int (*funcPointer)) fun2() {
    cout << "fun1: " << typeid(fun1).name() << "  " << fun1 << "\n";
    cout << "&fun1: " << typeid(&fun1).name() << "  " << &fun1 << "\n";
    cout << "fptr: " << typeid(fptr).name() << "  " << fptr << "\n";
    cout << "*fptr: " << typeid(*fptr).name() << "  " << *fptr << "\n";
    cout << "*fptr: " << typeid(*fptr).name() << "  " << *fptr << "\n";
    cout << "*fptr: " << typeid(*fptr).name() << "  " << *fptr << "\n";
    return 0;
}
