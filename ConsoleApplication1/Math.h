#pragma once
#include <iostream>
#include <exception>
#include <math.h>
#include <string>
#include <stdlib.h>

namespace Math
{
    class MatrixException : public std::exception
    {
        const char* msg;
    public:
        MatrixException(const char* m) : msg(m) {}
        const char* what() const noexcept override { return msg; }
    };

    class Fraction
    {
        int num{ 1 };
        int den{ 1 };

        int nod(int a, int b)
        {
            while (b != 0)
            {
                int t = b;
                b = a % b;
                a = t;
            }
            return a;
        }

        void simplify()
        {
            int d = nod(abs(num), abs(den));
            num /= d;
            den /= d;
        }

    public:
        Fraction();
        Fraction(int n, int d);
        Fraction(Fraction&& other);

        void input();
        void output() const;

        Fraction operator+(const Fraction& r) const;
        Fraction operator-(const Fraction& r) const;
        Fraction operator*(const Fraction& r) const;
        Fraction operator/(const Fraction& r) const;
    };

    template<typename T>
    class Matrix
    {
        T** data{ nullptr };
        size_t rows{ 0 };
        size_t cols{ 0 };

        void allocate(size_t r, size_t c)
        {
            rows = r;
            cols = c;

            data = new T * [rows];
            for (size_t i = 0; i < rows; i++)
                data[i] = new T[cols];
        }

        void clear()
        {
            if (data)
            {
                for (size_t i = 0; i < rows; i++)
                    delete[] data[i];

                delete[] data;
                data = nullptr;
            }
        }

    public:
        Matrix() {}

        Matrix(size_t r, size_t c)
        {
            allocate(r, c);
        }

        ~Matrix()
        {
            clear();
        }

        void fillKeyboard()
        {
            std::cout << "¬ведите элементы матрицы " << rows << "x" << cols << ":\n";

            for (size_t i = 0; i < rows; i++)
                for (size_t j = 0; j < cols; j++)
                {
                    std::cout << "[" << i << "][" << j << "] = ";
                    std::cin >> data[i][j];
                }
        }

        void display() const
        {
            for (size_t i = 0; i < rows; i++)
            {
                for (size_t j = 0; j < cols; j++)
                    std::cout << data[i][j] << "\t";
                std::cout << "\n";
            }
        }

        T findMax() const
        {
            T max = data[0][0];
            for (size_t i = 0; i < rows; i++)
                for (size_t j = 0; j < cols; j++)
                    if (data[i][j] > max)
                        max = data[i][j];
            return max;
        }

        T findMin() const
        {
            T min = data[0][0];
            for (size_t i = 0; i < rows; i++)
                for (size_t j = 0; j < cols; j++)
                    if (data[i][j] < min)
                        min = data[i][j];
            return min;
        }

        Matrix operator+(const Matrix& o) const
        {
            if (rows != o.rows || cols != o.cols)
                throw MatrixException("ќшибка размера матрицы (+)");

            Matrix r(rows, cols);

            for (size_t i = 0; i < rows; i++)
                for (size_t j = 0; j < cols; j++)
                    r.data[i][j] = data[i][j] + o.data[i][j];

            return r;
        }
    };

}

namespace Education
{
    class Equation
    {
    protected:
        std::string name;

    public:
        Equation(const std::string& n);
        virtual ~Equation();

        virtual void findRoots(double&, double&, int&) const = 0;
        virtual void printEquation() const = 0;

        virtual void printRootsInfo() const;
    };

    class LinearEquation : public Equation
    {
        double a, b;

    public:
        LinearEquation(double a, double b);

        void findRoots(double&, double&, int&) const override;
        void printEquation() const override;
    };

    class QuadraticEquation : public Equation
    {
        double a, b, c;

    public:
        QuadraticEquation(double a, double b, double c);

        void findRoots(double&, double&, int&) const override;
        void printEquation() const override;
    };
}