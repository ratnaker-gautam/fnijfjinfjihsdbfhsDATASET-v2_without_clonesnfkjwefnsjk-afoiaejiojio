//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: rigorous
#include <stdio.h>
#include <math.h>

int main() {
    int num_cases = 10; // number of cases to test

    // Case 1: Basic Arithmetic
    printf("Case 1: Basic Arithmetic\n");
    int a = 10, b = 5;
    int c = a + b;
    int d = a - b;
    int e = a * b;
    int f = a / b;
    printf("a + b = %d\n", c);
    printf("a - b = %d\n", d);
    printf("a * b = %d\n", e);
    printf("a / b = %d\n", f);

    // Case 2: Exponentiation
    printf("Case 2: Exponentiation\n");
    int x = 2;
    int y = 3;
    int z = pow(x, y);
    printf("2^3 = %d\n", z);

    // Case 3: Roots
    printf("Case 3: Roots\n");
    int r = sqrt(16);
    printf("sqrt(16) = %d\n", r);

    // Case 4: Modular Arithmetic
    printf("Case 4: Modular Arithmetic\n");
    int m = 100;
    int n = 5;
    int k = (m % n) * (m / n);
    printf("(100 % 5) * (100 / 5) = %d\n", k);

    // Case 5: Trigonometry
    printf("Case 5: Trigonometry\n");
    double angle = 30;
    double sin_angle = sin(angle);
    double cos_angle = cos(angle);
    printf("sin(30) = %f\n", sin_angle);
    printf("cos(30) = %f\n", cos_angle);

    // Case 6: Random Numbers
    printf("Case 6: Random Numbers\n");
    int random_num = rand() % 10;
    printf("rand() % 10 = %d\n", random_num);

    return 0;
}