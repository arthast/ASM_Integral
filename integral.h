#ifndef INTEGRAL_H
#define INTEGRAL_H


static const double EPS = 0.000001;
static const double p = 1. / 3;

typedef double afunc(double);

// The structure used to return the root, the number of iterations, and an error code.
typedef struct answerRoot {
    char code;
    double r;
    int cnt;
} answerRoot;

answerRoot root(afunc *f, afunc *g,
                afunc *fd, afunc *gd,
                double a, double b, double eps);

answerRoot check_errors(answerRoot answer);

double integral(afunc *f, double a, double b, double eps);

#endif //INTEGRAL_H
