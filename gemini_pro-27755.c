//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: romantic
#include <stdio.h>
#include <math.h>

typedef int (*Operation)(int, int);

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    return a / b;
}

int modulo(int a, int b) {
    return a % b;
}

int power(int a, int b) {
    return pow(a, b);
}

int factorial(int a) {
    int result = 1;
    for (int i = 1; i <= a; i++) {
        result *= i;
    }
    return result;
}

void printMenu() {
    printf("Welcome to the Love Calculator!\n");
    printf("Please select an operation:\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Modulo (%)\n");
    printf("6. Power (^)\n");
    printf("7. Factorial (!)\n");
    printf("8. Quit\n");
}

int main() {
    int choice;
    int num1, num2;
    int result;
    Operation operation;

    do {
        printMenu();
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                operation = add;
                break;
            case 2:
                operation = subtract;
                break;
            case 3:
                operation = multiply;
                break;
            case 4:
                operation = divide;
                break;
            case 5:
                operation = modulo;
                break;
            case 6:
                operation = power;
                break;
            case 7:
                operation = factorial;
                break;
            case 8:
                printf("Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
                continue;
        }

        printf("Enter two numbers: ");
        scanf("%d %d", &num1, &num2);

        result = operation(num1, num2);

        printf("The result is: %d\n", result);
    } while (choice != 8);

    return 0;
}