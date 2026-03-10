#include <iostream>
#include "Header.h"

using namespace std;

int main() {
    system("chcp 1251 > nul");

    cout << "--- 1. Введення першої функції f1 ---" << endl;
    Function f1;
    f1.Read();
    cout << "f1: "; f1.Display();

    cout << "\n--- 2. Обчислення f1(x) ---" << endl;
    double x;
    cout << "Введіть x: "; cin >> x;
    cout << "f1(" << x << ") = " << f1.Calculate(x) << endl;

    cout << "\n--- 3. Введення другої функції f2 ---" << endl;
    Function f2;
    f2.Read();
    cout << "f2: "; f2.Display();

    cout << "\n--- 4. Результат додавання (f1 + f2) ---" << endl;
    Function f3 = f1.Add(f2);
    f3.Display();

    cout << "\n--- 5. Результат віднімання (f1 - f2) ---" << endl;
    Function f4 = f1.Sub(f2);
    f4.Display();

    cout << "\n--- 6. Результат множення (f1 * f2) ---" << endl;
    Function f5 = f1.Mul(f2);
    f5.Display();

    cout << "\n--- 7. Робота з масивом об'єктів та методом Init() ---" << endl;

    Function funcArray[18];

    double coeffs[] = { 5.0, 10.0 };

    funcArray[0].Init(1, coeffs);  
    funcArray[1] = f5;

    for (int i = 0; i < 2; ++i) {
        cout << "Масив [" << i << "]: ";
        funcArray[i].Display();
    }

    return 0;
}