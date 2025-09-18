#include <math.h>
#include <stdio.h>
#include <string.h>

#include "integral.h"

extern double f1(double), f1d(double), f1dd(double);
extern double f2(double), f2d(double), f2dd(double);
extern double f3(double), f3d(double), f3dd(double);

afunc *FUNCTIONS[3] = {f1, f2, f3};
afunc *FUNCTIONSD[3] = {f1d, f2d, f3d};
afunc *FUNCTIONSDD[3] = {f1dd, f2dd, f3dd};

void get_roots(answerRoot *roots, double eps) {
    roots[0] = check_errors(root(f1, f3, f1d, f3d, 0.1, 3, eps));
    roots[1] = check_errors(root(f2, f3, f2d, f3d, 0.1, 3, eps));
    roots[2] = check_errors(root(f1, f2, f1d, f2d, 0.1, 3, eps));
}

void print_roots(double eps, int iterations) {
    answerRoot roots[3];
    get_roots(roots, eps);
    if (iterations == 0) {
        printf("%lf %lf %lf\n", roots[2].r, roots[0].r, roots[1].r);
        return;
    }
    printf("%d %d %d\n", roots[2].cnt, roots[0].cnt, roots[1].cnt);
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        answerRoot roots[3];
        get_roots(roots, EPS);

        double Integral13 = integral(f1, roots[0].r, roots[1].r, EPS) - integral(f3, roots[0].r, roots[1].r, EPS);
        double Integral12 = integral(f1, roots[1].r, roots[2].r, EPS) - integral(f2, roots[1].r, roots[2].r, EPS);
        printf("%lf", Integral12 + Integral13);
        return 0;
    }

    char *command = argv[1];
    if (strcmp(command, "--help") == 0 || strcmp(command, "-h") == 0) {
        printf("These is all commands, type `integral --help` or `integral -h` to see this list\n");
        printf("integral                                        calculate the area of a figure\n");
        printf("integral [--root || -r]                         output intersection points\n");
        printf("integral [--iterations || -i]                   output count of iterations\n");
        printf(
            "integral [--test-root || -R] [F1:F2:A:B:E:R]    output intersection point, absolute error, relative error\n");
        printf("integral [--test-integral || -I] [F:A:B:E:R]    output integral, absolute error, relative error\n");
    } else if (strcmp(command, "--root") == 0 || strcmp(command, "-r") == 0) {
        print_roots(EPS, 0);
    } else if (strcmp(command, "--iterations") == 0 || strcmp(command, "-i") == 0) {
        print_roots(EPS, 1);
    } else if (strcmp(command, "--test-root") == 0 || strcmp(command, "-R") == 0) {
        int F1, F2;
        double A, B, E, R;
        int count = sscanf(argv[2], "%d:%d:%lf:%lf:%lf:%lf", &F1, &F2, &A, &B, &E, &R);
        if (count != 6) {
            printf("Error: wrong number of arguments\n");
            return 0;
        }

        F1--;
        F2--;
        answerRoot x = check_errors(root(FUNCTIONS[F1], FUNCTIONS[F2],
                                         FUNCTIONSD[F1], FUNCTIONSD[F2],
                                         A, B, E));
        printf("%lf %lf %lf", x.r, fabs(R - x.r), fabs(R - x.r) / fabs(R));
    } else {
        int F;
        double A, B, E, R;
        int count = sscanf(argv[2], "%d:%lf:%lf:%lf:%lf", &F, &A, &B, &E, &R);
        if (count != 5) {
            printf("Error: wrong number of arguments\n");
            return 0;
        }

        double Integral = integral(FUNCTIONS[F - 1], A, B, E);
        printf("%lf %lf %lf", Integral, fabs(Integral - R), fabs(Integral - R) / fabs(R));
    }
    return 0;
}
