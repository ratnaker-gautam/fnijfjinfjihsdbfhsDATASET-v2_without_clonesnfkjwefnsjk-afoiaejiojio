//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ITERATIONS 1000
#define EPSILON 0.0001

void calculate(double a, double b, double *result) {
    double f(double x) {
        return (x * x * x) - a * x - b;
    }

    double x0 = -b / (3 * a);
    double x1 = -b / (2 * a);
    double x2 = -b / a;

    double fx0 = f(x0);
    double fx1 = f(x1);
    double fx2 = f(x2);

    if (fx0 < fx1) {
        if (fx0 < fx2) {
            *result = x0;
        } else {
            *result = x2;
        }
    } else {
        if (fx1 < fx2) {
            *result = x1;
        } else {
            *result = x2;
        }
    }
}

int main(int argc, char *argv[]) {
    srand(time(0));

    double a = rand() % 100 + 1;
    double b = rand() % 100 + 1;

    double result;

    clock_t start = clock();
    calculate(a, b, &result);
    clock_t finish = clock();

    double elapsed = (double) (finish - start) / CLOCKS_PER_SEC;

    printf("Result: %.4f\n", result);
    printf("Elapsed Time: %.4f seconds\n", elapsed);

    return 0;
}