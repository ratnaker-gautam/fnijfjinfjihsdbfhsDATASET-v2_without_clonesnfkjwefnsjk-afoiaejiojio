//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Colors for the Cyberpunk console
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

// Function prototypes
void printHeader();
void printMenu();
double calculate(double a, double b, char op);

int main() {
    double num1, num2, result;
    char op, cont;

    printHeader();
    
    do {
        printMenu();
        printf(CYAN "Enter your operation: " RESET);
        scanf(" %c", &op);

        if (op == 'q') {
            printf(RED "Exiting... Stay safe in the Neon Shadows!\n" RESET);
            break;
        }

        printf(CYAN "Enter first number: " RESET);
        scanf("%lf", &num1);
        printf(CYAN "Enter second number: " RESET);
        scanf("%lf", &num2);

        result = calculate(num1, num2, op);
        
        if (!isnan(result)) {
            printf(GREEN "Result: %.2lf\n" RESET, result);
        } else {
            printf(RED "Invalid operation!\n" RESET);
        }

        printf(YELLOW "Do you want to perform another calculation? (y/n): " RESET);
        scanf(" %c", &cont);
        
    } while(cont == 'y');

    return 0;
}

void printHeader() {
    printf(MAGENTA "=======================================\n");
    printf(WHITE "   Welcome to the Cyberpunk Calculator  \n");
    printf(MAGENTA "=======================================\n");
}

void printMenu() {
    printf(BLUE "\nAvailable Operations:\n" RESET);
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (x)\n");
    printf("4. Division (/)\n");
    printf("5. Power (^)\n");
    printf("6. Square Root (r)\n");
    printf("7. Logarithm (l)\n");
    printf("8. Exit (q)\n");
}

double calculate(double a, double b, char op) {
    switch (op) {
        case '+':
            return a + b;
        case '-':
            return a - b;
        case 'x':
            return a * b;
        case '/':
            if (b != 0) {
                return a / b;
            } else {
                printf(RED "Error: Division by zero!\n" RESET);
                return NAN;
            }
        case '^':
            return pow(a, b);
        case 'r':
            if (a >= 0) {
                return sqrt(a);
            } else {
                printf(RED "Error: Cannot calculate square root of a negative number!\n" RESET);
                return NAN;
            }
        case 'l':
            if (a > 0) {
                return log(a);
            } else {
                printf(RED "Error: Logarithm of a non-positive number!\n" RESET);
                return NAN;
            }
        default:
            return NAN;
    }
}