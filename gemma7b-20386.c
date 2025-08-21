//Gemma-7B DATASET v1.0 Category: Audio processing ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main()
{
    int i, j, k;
    long int n, m, l, x, y, z;
    double a, b, c, d, e, f, g, h, i1, i2, i3, i4, i5, j1, j2, j3, j4, j5;

    n = rand() % 1000;
    m = rand() % 1000;
    l = rand() % 1000;

    x = n + m + l;
    y = n - m + l;
    z = n * m * l;

    a = sin(x) + cos(y) - log(z);
    b = exp(a) * 2.0 - sqrt(a) / 3.0;
    c = fmod(b, 5.0) * 6.0 - abs(c) / 7.0;

    i1 = rand() % 10;
    i2 = rand() % 10;
    i3 = rand() % 10;
    i4 = rand() % 10;
    i5 = rand() % 10;

    j1 = rand() % 10;
    j2 = rand() % 10;
    j3 = rand() % 10;
    j4 = rand() % 10;
    j5 = rand() % 10;

    printf("The value of a is: %.2lf\n", a);
    printf("The value of b is: %.2lf\n", b);
    printf("The value of c is: %.2lf\n", c);

    printf("The value of i1 is: %d\n", i1);
    printf("The value of i2 is: %d\n", i2);
    printf("The value of i3 is: %d\n", i3);
    printf("The value of i4 is: %d\n", i4);
    printf("The value of i5 is: %d\n", i5);

    printf("The value of j1 is: %d\n", j1);
    printf("The value of j2 is: %d\n", j2);
    printf("The value of j3 is: %d\n", j3);
    printf("The value of j4 is: %d\n", j4);
    printf("The value of j5 is: %d\n", j5);

    return 0;
}