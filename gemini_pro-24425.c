//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Sherlock Holmes
/*
 *  Dr. Watson, I have devised this novel scientific calculator.
 *  It is elementary, my dear Watson!
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Elementary functions
double add(double a, double b) { return a + b; }
double subtract(double a, double b) { return a - b; }
double multiply(double a, double b) { return a * b; }
double divide(double a, double b) { return a / b; }

// Advanced functions
double power(double base, int exponent) { return pow(base, exponent); }
double squareRoot(double number) { return sqrt(number); }
double naturalLogarithm(double number) { return log(number); }
double exponential(double number) { return exp(number); }
double sine(double angle) { return sin(angle); }
double cosine(double angle) { return cos(angle); }
double tangent(double angle) { return tan(angle); }

// Constants
const double PI = 3.14159265358979323846;
const double E = 2.71828182845904523536;

// Command-line arguments
const char *USAGE = "Usage: calculator [operation] [number1] [number2]\n"
                    "Operations: +\n";

int main(int argc, char *argv[]) {
    // Elementary operations
    if (argv[1][0] == '+') {
        printf("The sum of %s and %s is: %.2f\n", argv[2], argv[3], add(atof(argv[2]), atof(argv[3])));
    } else if (argv[1][0] == '-') {
        printf("The difference of %s and %s is: %.2f\n", argv[2], argv[3], subtract(atof(argv[2]), atof(argv[3])));
    } else if (argv[1][0] == '*') {
        printf("The product of %s and %s is: %.2f\n", argv[2], argv[3], multiply(atof(argv[2]), atof(argv[3])));
    } else if (argv[1][0] == '/') {
        printf("The quotient of %s and %s is: %.2f\n", argv[2], argv[3], divide(atof(argv[2]), atof(argv[3])));
    }

    // Advanced operations
    else if (argv[1][0] == 'p') {
        printf("The power of %s to the %s is: %.2f\n", argv[2], argv[3], power(atof(argv[2]), atoi(argv[3])));
    } else if (argv[1][0] == 's') {
        printf("The square root of %s is: %.2f\n", argv[2], squareRoot(atof(argv[2])));
    } else if (argv[1][0] == 'l') {
        printf("The natural logarithm of %s is: %.2f\n", argv[2], naturalLogarithm(atof(argv[2])));
    } else if (argv[1][0] == 'e') {
        printf("The exponential of %s is: %.2f\n", argv[2], exponential(atof(argv[2])));
    } else if (argv[1][0] == 't') {
        printf("The sine of %s is: %.2f\n", argv[2], sine(atof(argv[2])));
    } else if (argv[1][0] == 'c') {
        printf("The cosine of %s is: %.2f\n", argv[2], cosine(atof(argv[2])));
    } else if (argv[1][0] == 'a') {
        printf("The tangent of %s is: %.2f\n", argv[2], tangent(atof(argv[2])));
    }

    // Constants
    else if (argv[1][0] == 'p' && argv[2][0] == 'i') {
        printf("The value of pi is: %.2f\n", PI);
    } else if (argv[1][0] == 'e' && argv[2][0] == 'u') {
        printf("The value of e is: %.2f\n", E);
    }

    // Invalid input
    else {
        printf("%s", USAGE);
    }

    return 0;
}