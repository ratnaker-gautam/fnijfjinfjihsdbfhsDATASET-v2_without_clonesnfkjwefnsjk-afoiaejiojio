//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT 100

// Function prototypes
void display_welcome();
void display_menu();
void execute_operation(char operation, double operand1, double operand2);
double get_input(char *prompt);
double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
double divide(double a, double b);
double power(double base, double exponent);
double square_root(double a);

int main() {
    char operation;
    double operand1, operand2;

    display_welcome();

    while (1) {
        display_menu();
        operation = getchar();
        getchar(); // To consume the newline after the operation
        
        switch (operation) {
            case 'q':
                printf("The dawn is approaching, walk into it with knowledge...\n");
                exit(0);
            case '1':
                operand1 = get_input("Enter first operand: ");
                operand2 = get_input("Enter second operand: ");
                execute_operation('+', operand1, operand2);
                break;
            case '2':
                operand1 = get_input("Enter first operand: ");
                operand2 = get_input("Enter second operand: ");
                execute_operation('-', operand1, operand2);
                break;
            case '3':
                operand1 = get_input("Enter first operand: ");
                operand2 = get_input("Enter second operand: ");
                execute_operation('*', operand1, operand2);
                break;
            case '4':
                operand1 = get_input("Enter first operand: ");
                operand2 = get_input("Enter second operand: ");
                execute_operation('/', operand1, operand2);
                break;
            case '5':
                operand1 = get_input("Enter base: ");
                operand2 = get_input("Enter exponent: ");
                printf("The result is: %.2f\n", power(operand1, operand2));
                break;
            case '6':
                operand1 = get_input("Enter the number: ");
                printf("The result is: %.2f\n", square_root(operand1));
                break;
            default:
                printf("In this broken world, we forget not the value of our choices.\n");
                break;
        }
        printf("\n");
    }

    return 0;
}

void display_welcome() {
    printf("======================================\n");
    printf("    WELCOME TO THE ABYSS CALCULATOR\n");
    printf("======================================\n");
    printf("In these times of chaos, find solace in calculations.\n");
}

void display_menu() {
    printf("\nChoose your operation (or 'q' to quit):\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square Root (√)\n");
}

double get_input(char *prompt) {
    double value;
    printf("%s", prompt);
    scanf("%lf", &value);
    getchar(); // To consume the newline after the input
    return value;
}

void execute_operation(char operation, double operand1, double operand2) {
    double result;
    switch (operation) {
        case '+':
            result = add(operand1, operand2);
            break;
        case '-':
            result = subtract(operand1, operand2);
            break;
        case '*':
            result = multiply(operand1, operand2);
            break;
        case '/':
            if (operand2 == 0) {
                printf("In a world of scarcity, we cannot divide by zero!\n");
                return;
            }
            result = divide(operand1, operand2);
            break;
        default:
            printf("The cosmos rebukes this operation.\n");
            return;
    }
    printf("The result is: %.2f\n", result);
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
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double a) {
    if (a < 0) {
        printf("Beware! The darkness cannot yield a square root.\n");
        return -1;
    }
    return sqrt(a);
}