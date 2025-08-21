//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: optimized
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define M 1000
#define N 10000

int main() {
    int i, j, k;
    double a, b, c, d, e, f;
    double sum = 0;
    double product = 1;
    double quotient = 1;
    double remainder = 0;
    char str[M];

    // Exercise 1: Evaluate the expression 2^(M-1) + 3^N
    a = pow(2, M - 1);
    b = pow(3, N);
    c = a + b;
    d = pow(c, 2);
    e = d * 2;
    f = pow(e, 3);
    sum = a + b + c + d + e + f;
    product = a * b * c * d * e * f;
    quotient = a / b / c / d / e / f;
    remainder = fmod(a, b);

    // Exercise 2: Evaluate the expression sin(M * pi / 180) + cos(N * pi / 180)
    a = M * M_PI / 180;
    b = N * M_PI / 180;
    c = sin(a) + cos(b);
    d = sin(c) * cos(b);
    e = cos(a) * sin(c);
    f = sin(e) * cos(d);
    sum = a + b + c + d + e + f;
    product = a * b * c * d * e * f;
    quotient = a / b / c / d / e / f;
    remainder = fmod(a, b);

    // Exercise 3: Evaluate the expression 2^M * 3^N + 1
    a = pow(2, M);
    b = pow(3, N);
    c = a * b;
    d = pow(c, 2);
    e = d * 2;
    f = pow(e, 3);
    sum = a + b + c + d + e + f;
    product = a * b * c * d * e * f;
    quotient = a / b / c / d / e / f;
    remainder = fmod(a, b);

    // Output the results
    printf("Exercise 1: %f + %f = %f\n", a, b, sum);
    printf("Exercise 2: %f + %f = %f\n", a, b, sum);
    printf("Exercise 3: %f * %f + 1 = %f\n", a, b, product, sum);
    printf("Quotient: %f\n", quotient);
    printf("Remainder: %f\n", remainder);

    return 0;
}