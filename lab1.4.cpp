#include "Header.h"
#include <iostream>
#include <sstream>
#include <cmath>

Function::Function() : n(0), a(new double[13] {0}) {}

Function::Function(int degree) {
    n = (degree >= 0) ? degree : 0;
    a = new double[n + 1] {0};
}

Function::Function(const Function& other) : n(other.n) {
    a = new double[n + 1];
    for (int i = 0; i <= n; ++i) a[i] = other.a[i];
}

Function::~Function() { delete[] a; }

void Function::SetN(int value) {
    if (value >= 0) {
        double* new_a = new double[value + 1] {0};
        int min_n = (value < n) ? value : n;
        for (int i = 0; i <= min_n; ++i) new_a[i] = a[i];
        delete[] a;
        a = new_a;
        n = value;
    }
}

void Function::SetA(int index, double value) {
    if (index >= 0 && index <= n) a[index] = value;
}

double Function::GetA(int index) const {
    return (index >= 0 && index <= n) ? a[index] : 0;
}

bool Function::Init(int degree, const double* coeffs) {
    if (degree < 0) return false;
    SetN(degree);
    for (int i = 0; i <= degree; ++i) a[i] = coeffs[i];
    return true;
}

void Function::Read() {
    int degree;
    cout << "¬вед≥ть степ≥нь многочлена n: "; cin >> degree;
    SetN(degree);
    for (int i = 0; i <= n; ++i) {
        cout << "a[" << i << "] = "; cin >> a[i];
    }
}

string Function::toString() const {
    stringstream sout;
    sout << "P(x) = ";
    for (int i = 0; i <= n; ++i) {
        if (i > 0 && a[i] >= 0) sout << " + ";
        else if (i > 0 && a[i] < 0) sout << " - ";
        else if (i == 0 && a[i] < 0) sout << "-";

        if (a[i] != 0 || n == 0) {
            sout << abs(a[i]);
            if (i > 0) sout << "*x";
            if (i > 1) sout << "^" << i;
        }
    }
    return sout.str();
}

void Function::Display() const { cout << toString() << endl; }

double Function::Calculate(double x) const {
    double res = 0;
    for (int i = 0; i <= n; ++i) res += a[i] * pow(x, i);
    return res;
}

Function Function::Add(const Function& other) const {
    int max_n = (n > other.n) ? n : other.n;
    Function res(max_n);
    for (int i = 0; i <= max_n; ++i) {
        res.SetA(i, GetA(i) + other.GetA(i));
    }
    return res;
}

Function Function::Sub(const Function& other) const {
    int max_n = (n > other.n) ? n : other.n;
    Function res(max_n);
    for (int i = 0; i <= max_n; ++i) {
        res.SetA(i, GetA(i) - other.GetA(i));
    }
    return res;
}

Function Function::Mul(const Function& other) const {
    Function res(n + other.n);
    for (int i = 0; i <= n; ++i) {
        for (int j = 0; j <= other.n; ++j) {
            double current = res.GetA(i + j);
            res.SetA(i + j, current + a[i] * other.a[j]);
        }
    }
    return res;
}

Function& Function::operator=(const Function& other) {
    if (this != &other) {
        delete[] a;
        n = other.n;
        a = new double[n + 1];
        for (int i = 0; i <= n; ++i) a[i] = other.a[i];
    }
    return *this;
}