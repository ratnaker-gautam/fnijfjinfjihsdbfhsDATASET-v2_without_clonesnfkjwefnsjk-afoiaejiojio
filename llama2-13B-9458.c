//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PI 3.14159
#define EULER_MACGRATH (2*PI*PI)

int main() {
    double a, b, c, d, e, f, g;
    char str[100];

    // Initialize variables
    a = 1;
    b = 2;
    c = 3;
    d = 4;
    e = 5;
    f = 6;
    g = 7;

    // Perform arithmetic operations
    c = a + b;
    d = c + d;
    e = d + e;
    f = e + f;
    g = f + g;

    // Evaluate expressions
    c = a * b * PI;
    d = c * EULER_MACGRATH;
    e = d * e;
    f = e * f;
    g = f * g;

    // Format results
    sprintf(str, "Arithmetic Operations and Expressions\n");
    printf("%s\n", str);
    printf("a + b = %f\n", c);
    printf("c + d = %f\n", d);
    printf("d + e = %f\n", e);
    printf("e + f = %f\n", f);
    printf("f + g = %f\n", g);
    printf("a * b * PI = %f\n", c);
    printf("d * EULER_MACGRATH = %f\n", d);
    printf("e * f = %f\n", e);
    printf("f * g = %f\n", g);

    return 0;
}