#include "Math.h"

namespace Math
{
    Fraction::Fraction() {}

    Fraction::Fraction(int n, int d) : num(n), den(d)
    {
        if (den == 0)
            throw MatrixException("Нулевой знаменатель");
    }

    Fraction::Fraction(Fraction&& other)
    {
        num = other.num;
        den = other.den;
        other.num = 0;
        other.den = 1;
    }

    void Fraction::input()
    {
        std::cout << "Введите дробь (числитель, знаменатель): ";

        do
        {
            std::cin >> num >> den;

            if (den == 0)
                std::cout << "Ошибка! Повторите ввод: ";

        } while (den == 0);
    }

    void Fraction::output() const
    {
        std::cout << num;
        if (den != 1)
            std::cout << "/" << den;
    }

    Fraction Fraction::operator+(const Fraction& r) const
    {
        return Fraction(num * r.den + r.num * den, den * r.den);
    }

    Fraction Fraction::operator-(const Fraction& r) const
    {
        return Fraction(num * r.den - r.num * den, den * r.den);
    }

    Fraction Fraction::operator*(const Fraction& r) const
    {
        return Fraction(num * r.num, den * r.den);
    }

    Fraction Fraction::operator/(const Fraction& r) const
    {
        if (r.num == 0)
            throw MatrixException("Деление на ноль");

        return Fraction(num * r.den, den * r.num);
    }
}

namespace Education
{

    Equation::Equation(const std::string& n)
        : name(n)
    {
    }

    Equation::~Equation()
    {
    }

    void Equation::printRootsInfo() const
    {
        double x1 = 0, x2 = 0;
        int count = 0;

        findRoots(x1, x2, count);

        std::cout << name << "\n";

        if (count == 0)
            std::cout << "Нет корней\n";
        else if (count == 1)
            std::cout << "Корень: " << x1 << "\n";
        else
            std::cout << "Корни: " << x1 << " и " << x2 << "\n";
    }

    LinearEquation::LinearEquation(double a, double b)
        : Equation("Линейное уравнение"), a(a), b(b) {
    }

    void LinearEquation::findRoots(double& x1, double&, int& count) const
    {
        if (a == 0)
            count = 0;
        else
        {
            x1 = -b / a;
            count = 1;
        }
    }

    void LinearEquation::printEquation() const
    {
        std::cout << a << "x + " << b << " = 0\n";
    }

    QuadraticEquation::QuadraticEquation(double a, double b, double c)
        : Equation("Квадратное уравнение"), a(a), b(b), c(c) {
    }

    void QuadraticEquation::findRoots(double& x1, double& x2, int& count) const
    {
        double d = b * b - 4 * a * c;

        if (d > 0)
        {
            x1 = (-b + std::sqrt(d)) / (2 * a);
            x2 = (-b - std::sqrt(d)) / (2 * a);
            count = 2;
        }
        else if (d == 0)
        {
            x1 = -b / (2 * a);
            count = 1;
        }
        else
        {
            count = 0;
        }
    }

    void QuadraticEquation::printEquation() const
    {
        std::cout << a << "x^2 + " << b << "x + " << c << " = 0\n";
    }
}