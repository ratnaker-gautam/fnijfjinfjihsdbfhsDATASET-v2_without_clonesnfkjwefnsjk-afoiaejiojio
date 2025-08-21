//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 10
#define EPS 1e-6
#define MAX_ITER 1000

double f(double x) {
    return x * x * x - 2 * x + 1;
}

double df(double x) {
    return 3 * x * x - 2;
}

double newton(double x0, double tol) {
    double x1, fx, dfx;
    int iter = 0;

    x1 = x0;
    fx = f(x1);
    dfx = df(x1);

    while (fabs(dfx) > tol && iter < MAX_ITER) {
        x1 -= fx / dfx;
        fx = f(x1);
        dfx = df(x1);
        iter++;
    }

    return x1;
}

int main() {
    double x0, x1, tol, t1, t2;
    int i, iter;

    srand(time(NULL));
    x0 = -10.0 + rand() % 21;
    tol = pow(10.0, -3.0 + rand() % 4);

    t1 = clock();
    x1 = newton(x0, tol);
    t2 = clock();

    printf("Initial guess: %f\n", x0);
    printf("Root: %f\n", x1);
    printf("Iterations: %d\n", iter);
    printf("Tolerance: %f\n", tol);
    printf("Time: %f seconds\n", (double)(t2 - t1) / CLOCKS_PER_SEC);

    return 0;
}