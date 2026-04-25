#include <iostream>

using std::cout;

void f1(int arr[][5], int numRows) {
    for (int i=0; i<numRows; i++) {
        for (int j=0; j<5; j++) {
            cout << arr[i][j];
        }
    }
    cout << "\n";
}
// These are invalid because only the first dimension of the array can be undefined
// void f2(int arr[2][], int numCols) {
//     for (int i=0; i<2; i++) {
//         for (int j=0; j<numCols; j++) {
//             cout << arr[i][j];
//         }
//     }
//     cout << "\n";
// }
// void f3(int arr[][], int numCols, int numRows) {
//     for (int i=0; i<numRows; i++) {
//         for (int j=0; j<numCols; j++) {
//             cout << arr[i][j];
//         }
//     }
//     cout << "\n";
// }
void f4(int *arr, int numCols, int numRows) {
    for (int i=0; i<numRows; i++) {
        for (int j=0; j<numCols; j++) {
            cout << *(arr + (i*numCols + j));
        }
    }
    cout << "\n";
}
void f5(int (*arr)[5], int numCols, int numRows) {
    for (int i=0; i<numRows; i++) {
        for (int j=0; j<numCols; j++) {
            cout << arr[i][j];
        }
    }
    cout << "\n";
}
int main() {
    int matrix[2][5] = {{1,2,3,4,5}, {6,7,8,9,10}};
    cout << "expression               " << "type      " << "value\n";
    cout << "matrix[7]:               " << typeid(matrix[7]).name() << "      " << matrix[7] << "\n";
    cout << "*matrix[7]:              " << typeid(*matrix[7]).name() << "     " << *matrix[7] << "\n";
    cout << "matrix:                  " << typeid(matrix).name() << "   " << matrix << "\n";
    cout << "*matrix:                 " << typeid(*matrix).name() << "      " << *matrix << "\n";
    cout << "&matrix:                 " << typeid(&matrix).name() << "  " << &matrix << "\n";
    cout << "&matrix[0]:              " << typeid(&matrix[0]).name() << "     " << &matrix[0] << "\n";
    cout << "&matrix[0][0]:           " << typeid(&matrix[0][0]).name() << "        " << &matrix[0][0] << "\n";
    cout << "f1(matrix, 2):           ";
    f1(matrix, 2);
    // f2(matrix, 5);
    // f3(matrix, 5, 2);
    cout << "f2(&matrix[0][0], 5, 2): ";
    f4(&matrix[0][0], 5, 2);
    cout << "f5(matrix, 5, 2):        ";
    f5(matrix, 5, 2);

    return 0;
}
