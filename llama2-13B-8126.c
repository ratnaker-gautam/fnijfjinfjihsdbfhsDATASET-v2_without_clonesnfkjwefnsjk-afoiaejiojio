//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Definition of the mathematical functions
double sin(double x);
double cos(double x);
double tan(double x);
double asin(double x);
double acos(double x);
double atan(double x);

// Definition of the exercise functions
double exercise1(double x, double y);
double exercise2(double x, double y);
double exercise3(double x, double y);

int main() {
    // Exercise 1: Evaluate the following expression using the mathematical functions
    double x = 2;
    double y = 3;
    double z = exercise1(x, y);
    printf("z = %f\n", z);

    // Exercise 2: Evaluate the following expression using the mathematical functions
    x = 4;
    y = 5;
    z = exercise2(x, y);
    printf("z = %f\n", z);

    // Exercise 3: Evaluate the following expression using the mathematical functions
    x = 1;
    y = 2;
    z = exercise3(x, y);
    printf("z = %f\n", z);

    return 0;
}

// Function to evaluate the expression x^2 + y^2
double exercise1(double x, double y) {
    return x * x + y * y;
}

// Function to evaluate the expression x^2 - y^2
double exercise2(double x, double y) {
    return x * x - y * y;
}

// Function to evaluate the expression atan(x/y)
double exercise3(double x, double y) {
    return atan(x / y);
}