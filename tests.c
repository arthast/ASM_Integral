#include <math.h>
#include <stdio.h>
#include "integral.h"

double func1(double x) {
    return pow(x, 3) * 5 - 1;
}

double func1d(double x) {
    return pow(x, 2) * 15;
}

double func1dd(double x) {
    return x * 30;
}

double func2(double x) {
    return log(x) + 1;
}

double func2d(double x) {
    return 1 / x;
}

double func2dd(double x) {
    return -1 / pow(x, 2);
}

double func3(double x) {
    return pow(3, x) / 10;
}

double func3d(double x) {
    return pow(3, x) * log(3) / 10;
}

double func3dd(double x) {
    return pow(3, x) * log(3) * log(3) / 10;
}

int main() {
    double root1 = check_errors(root(func1, func2, func1d, func2d, 0.4, 1, EPS)).r;
    printf("Root between `5 * x^3 - 1` and `ln(x) + 1`: %lf, should be: 0.6875\n", root1);

    double root2 = check_errors(root(func1, func3, func1d, func3d, 0.4, 1, EPS)).r;
    printf("Root between `5 * x^3 - 1` and `3 ^ x / 10`: %lf, should be: 0.6210\n", root2);

    double root3 = check_errors(root(func2, func3, func2d, func3d, 0.4, 1, EPS)).r;
    printf("Root between `ln(x) + 1` and `3 ^ x / 10`: %lf, should be: 0.4320\n\n", root3);

    double integral1 = integral(func1, 0, 3, EPS);
    printf("Integral `5 * x^3 - 1` between 0 and 3 = %lf, should be: 98.25\n", integral1);

    double integral2 = integral(func2, 0.2, 0.5, EPS);
    printf("Integral `ln(x) + 1` between 0.2 and 0.5 = %lf, should be: -0.0247\n", integral2);

    double integral3 = integral(func3, -0.6, 0.2, EPS);
    printf("Integral `3 ^ x / 10` between -0.6 and 0.2 = %lf, should be: 0.0663\n", integral3);
    return 0;
}
