#pragma once
#include <string>

using namespace std;

class Function {
private:
    int n;          
    double* a;      

public:

    int GetN() const { return n; }
    double GetA(int index) const;
    void SetN(int value);
    void SetA(int index, double value);


    bool Init(int degree, const double* coeffs);
    void Read();
    void Display() const;
    string toString() const;


    double Calculate(double x) const;
    Function Add(const Function& other) const;
    Function Sub(const Function& other) const;
    Function Mul(const Function& other) const;


    Function();
    Function(int degree);
    Function(const Function& other);
    ~Function();

    Function& operator=(const Function& other);
};