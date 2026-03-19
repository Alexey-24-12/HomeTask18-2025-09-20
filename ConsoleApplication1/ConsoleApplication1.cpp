#include "Math.h"

using namespace std;

int main()
{
    setlocale(LC_ALL, "Russian");

    try
    {
        Math::Fraction f1, f2;

        cout << "Первая дробь:\n";
        f1.input();

        cout << "Вторая дробь:\n";
        f2.input();

        cout << "Результат: ";
        f1.output();
        cout << " + ";
        f2.output();
        cout << " = ";
        (f1 + f2).output();
        cout << "\n\n";

        int n, m;

        cout << "Размер матрицы (столбцы, строки): ";
        cin >> n >> m;

        Math::Matrix<int> m1(n, m);

        cout << "Матрица:\n";
        m1.fillKeyboard();

        cout << "\nМатрица:\n";
        m1.display();

        cout << "MAX: " << m1.findMax() << "\n";
        cout << "MIN: " << m1.findMin() << "\n\n";

        int type;
        cout << "Тип уравнения (1 - линейное, 2 - квадратное): ";
        cin >> type;

        Education::Equation* eq = nullptr;

        if (type == 1)
        {
            double a, b;
            cout << "a b: ";
            cin >> a >> b;
            eq = new Education::LinearEquation(a, b);
        }
        else
        {
            double a, b, c;
            cout << "a b c: ";
            cin >> a >> b >> c;
            eq = new Education::QuadraticEquation(a, b, c);
        }

        eq->printRootsInfo();
        delete eq;
    }
    catch (const std::exception& e)
    {
        cout << "Ошибка: " << e.what() << endl;
    }

    return 0;
}