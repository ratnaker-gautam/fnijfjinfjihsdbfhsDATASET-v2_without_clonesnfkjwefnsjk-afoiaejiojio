//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: shocked
#include <stdio.h>
#include <math.h>

#define MAX_OPERATIONS 100

void showMenu();
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exp);
double squareRoot(double a);
double factorial(int n);
void computeAndDisplay(char operation, double a, double b);

int main() {
    char choice;
    double num1, num2;

    while (1) {
        showMenu();
        printf("Enter your choice (press 'q' to quit): ");
        choice = getchar();
        getchar(); // to consume the newline character

        if (choice == 'q' || choice == 'Q') {
            printf("Exiting... Until next time!\n");
            break;
        }

        printf("Enter first number: ");
        scanf("%lf", &num1);
        if (choice != 's' && choice != 'r' && choice != 'f') {  // if the operation is not square, root, or factorial
            printf("Enter second number: ");
            scanf("%lf", &num2);
        }

        computeAndDisplay(choice, num1, num2);
    }

    return 0;
}

void showMenu() {
    printf("\n==================== Shocked Scientific Calculator ====================\n");
    printf("Choose an operation:\n");
    printf("a: Addition\n");
    printf("s: Subtraction\n");
    printf("m: Multiplication\n");
    printf("d: Division\n");
    printf("p: Power\n");
    printf("r: Square Root\n");
    printf("f: Factorial\n");
    printf("q: Quit\n");
    printf("=======================================================================\n");
}

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

double divide(double a, double b) {
    if (b == 0) {
        printf("Whoa! Division by zero! That's not possible! Try again.\n");
        return NAN; // Not a Number
    }
    return a / b;
}

double power(double base, double exp) {
    return pow(base, exp);
}

double squareRoot(double a) {
    if (a < 0) {
        printf("Yikes! Cannot compute the square root of a negative number... Going complex!\n");
        return NAN; // Not a Number
    }
    return sqrt(a);
}

double factorial(int n) {
    if (n < 0) {
        printf("Oh no! Factorial is not defined for negative numbers! What a disaster!\n");
        return NAN; // Not a Number
    }
    return (n == 0 || n == 1) ? 1 : n * factorial(n - 1);
}

void computeAndDisplay(char operation, double a, double b) {
    double result;
    switch (operation) {
        case 'a':
            result = add(a, b);
            printf("Result: %.2lf + %.2lf = %.2lf\n", a, b, result);
            break;
        case 's':
            result = subtract(a, b);
            printf("Result: %.2lf - %.2lf = %.2lf\n", a, b, result);
            break;
        case 'm':
            result = multiply(a, b);
            printf("Result: %.2lf * %.2lf = %.2lf\n", a, b, result);
            break;
        case 'd':
            result = divide(a, b);
            if (!isnan(result)) printf("Result: %.2lf / %.2lf = %.2lf\n", a, b, result);
            break;
        case 'p':
            result = power(a, b);
            printf("Result: %.2lf ^ %.2lf = %.2lf\n", a, b, result);
            break;
        case 'r':
            result = squareRoot(a);
            if (!isnan(result)) printf("Result: √%.2lf = %.2lf\n", a, result);
            break;
        case 'f':
            printf("Calculating factorial of %d... Expecting a shock!\n", (int)a);
            result = factorial((int)a);
            if (!isnan(result)) printf("Result: %d! = %.0lf\n", (int)a, result);
            break;
        default:
            printf("Whoa! That's not an operation I know! Try again...\n");
    }
}