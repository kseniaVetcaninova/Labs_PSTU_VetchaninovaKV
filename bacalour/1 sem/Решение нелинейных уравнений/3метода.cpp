#include <iostream>
#include <cmath>
using namespace std;

double f(double x)
{ 
    return 0.25 * x * x * x + x - 1.2502;
}
double df(double x) 
{
    return 0.75 * x * x + 1.0;
}

double phi(double x) 
{
    return x - 0.25 * f(x);
}
double bisection(double (*func)(double), double a, double b, double eps, int& steps) 
{
    steps = 0;
    double c = a;
    while ((b - a) > eps) 
    {
        c = (a + b) / 2.0;
        steps++;
        if (func(c) == 0.0) 
        {
            break;
        } else if (func(a) * func(c) < 0) {
            b = c;
        } else 
            a = c;
    }
    return (a + b) / 2.0;
}

double newton(double (*func)(double), double (*dfunc)(double), double x0, double eps, int& steps) 
{
    steps = 0;
    double x_prev = x0;
    double x_curr = x_prev - func(x_prev) / dfunc(x_prev);
    steps++;

    while (fabs(x_curr - x_prev) > eps) 
    {
        x_prev = x_curr;
        x_curr = x_prev - func(x_prev) / dfunc(x_prev);
        steps++;
    }
    return x_curr;
}
double iteration(double (*phi_func)(double), double x0, double eps, int& steps) 
{
    steps = 0;
    double x_prev = x0;
    double x_curr = phi_func(x_prev);
    steps++;

    while (fabs(x_curr - x_prev) > eps) 
    {
        x_prev = x_curr;
        x_curr = phi_func(x_prev);
        steps++;
    }
    return x_curr;
}

int main() {
    setlocale(LC_ALL, ".65001");
    double a = 0.0, b = 2.0;
    double x0 = 2.0;
    double eps = 1e-6;
    int steps = 0;

    cout << "Решение уравнения 0.25x^3 + x - 1.2502 = 0 на отрезке [0; 2]" << endl;
    cout << "Точность: " << eps << "\n\n";

    double root_bisection = bisection(f, a, b, eps, steps);
    cout << "1. Метод половинного деления: x = " << root_bisection
         << " (итераций: " << steps << ")\n";

    double root_newton = newton(f, df, x0, eps, steps);
    cout << "2. Метод Ньютона:             x = " << root_newton
         << " (итераций: " << steps << ")\n";

    double root_iter = iteration(phi, x0, eps, steps);
    cout << "3. Метод простых итераций:    x = " << root_iter
         << " (итераций: " << steps << ")\n";

    return 0;
}
