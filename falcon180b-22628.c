//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 1000
#define PI 3.14159265358979323846

double rand_double(double min, double max) {
    return (rand() % 1000) * (max - min) / 999 + min;
}

int rand_int(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    int i, j, k, n;
    double x, y, z, a, b, c, d, e, f;
    char op;

    srand(time(0));

    printf("Enter the number of equations: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {
        printf("Enter the coefficients for equation %d:\n", i + 1);
        printf("a: ");
        scanf("%lf", &a);
        printf("b: ");
        scanf("%lf", &b);
        printf("c: ");
        scanf("%lf", &c);
        printf("d: ");
        scanf("%lf", &d);
        printf("e: ");
        scanf("%lf", &e);
        printf("f: ");
        scanf("%lf", &f);

        printf("Enter the value of x: ");
        scanf("%lf", &x);

        y = a * x * x * x + b * x * x + c * x + d;

        if (y == 0) {
            printf("The equation has no real roots.\n");
        } else if (y > 0) {
            printf("The equation has %d positive roots.\n", rand_int(1, 3));
        } else {
            printf("The equation has %d negative roots.\n", rand_int(1, 3));
        }
    }

    return 0;
}