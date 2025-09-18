#include <math.h>
#include <stdio.h>
#include "integral.h"

inline double F(afunc *f, afunc *g, const double x) {
    return f(x) - g(x);
}

// A function for calculating the intersection with the x-axis in the chord method
inline double dotChord(afunc *f, afunc *g, const double a, const double b) {
    return (a * F(f, g, b) - b * F(f, g, a)) / (F(f, g, b) - F(f, g, a));
}

// A function for calculating the intersection with the x-axis in the tangent method
inline double dotTangent(afunc *f, afunc *g,
                         afunc *fd, afunc *gd,
                         const double d) {
    return d - (F(f, g, d) / F(fd, gd, d));
}

// A function that determines the sign of F′(x) * F″(x)
int checkSigns(afunc *f, afunc *g, const double a, const double b, const double eps) {
    int firstCondition = (F(f, g, a) < 0); // If decreasing, then 0; otherwise, 1
    int secondCondition = 0;
    if (F(f, g, (a + b) / 2) - (F(f, g, a) + F(f, g, b)) / 2 < eps) // If below the chord, then 1; otherwise, 0
        secondCondition = 1;

    return (firstCondition == secondCondition);
}


answerRoot root(afunc *f, afunc *g,
                afunc *fd, afunc *gd,
                double a, double b, double eps) {
    answerRoot answer;
    answer.r = 0.0;
    answer.cnt = 0;
    answer.code = 0;

    // A check to ensure the chord and tangent methods can be used
    // if (F(f, g, a) * F(f, g, b) >= 0) {
    //     // equal signs f and g
    //     printf("puk1\n");
    //     answer.code = 0;
    //     return answer;
    // }
    //
    // if (F(fd, gd, a) * F(fd, gd, b) <= 0) {
    //     // different signs f` and g`
    //     printf("%lf\n", F(fd, gd, a) * F(fd, gd, b));
    //     answer.code = 0;
    //     return answer;
    // }
    //
    // if (F(fdd, gdd, a) * F(fdd, gdd, b) <= 0) {
    //     // different signs f`` and g``
    //     printf("puk3\n");
    //     answer.code = 0;
    //     return answer;
    // }
    // ---------------- //

    // Use method chord and
    while (b - a >= eps) {
        answer.cnt++;
        double c = dotChord(f, g, a, b);
        if (checkSigns(f, g, a, b, eps)) {
            a = c;
            b = dotTangent(f, g, fd, gd, b);
        } else {
            b = c;
            a = dotTangent(f, g, fd, gd, a);
        }
    }

    answer.code = 1;
    answer.r = (a + b) / 2;
    return answer;
}

double integral(afunc *f, double a, double b, double eps) {
    int n = 10;
    double h = (b - a) / n;

    double IntSum = 0.5 * (f(a) + f(b)); // First sum n = 10
    for (int i = 1; i < n; i++) {
        IntSum += f(a + i * h);
    }
    IntSum *= h;

    double OldIntSum;
    do {
        OldIntSum = IntSum;
        IntSum = 0;
        h /= 2;
        for (int i = 1; i < 2 * n; i += 2)
            IntSum += f(a + i * h);
        n *= 2;
        IntSum *= h;
        IntSum += OldIntSum / 2;
        // new sum = Old / 2 + (F(a + i * (h / 2)) + ...) * (h / 2) when i = (1, n) +=2
    } while (p * fabs(IntSum - OldIntSum) > eps);

    return IntSum;
}

answerRoot check_errors(answerRoot answer) {
    if (answer.code == 0) {
        printf("Error: can't get a root");
        answer.r = NAN;
    }
    return answer;
}
