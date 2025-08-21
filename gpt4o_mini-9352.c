//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Function prototypes
double calculate(char operator, double num1, double num2);
void display_menu();
void clear_buffer();

int main() {
    double num1, num2, result;
    char operator;
    int running = 1;

    // Cyberpunk Style Header
    printf("\033[1;32mWelcome to the Vortex Cyber Calculatron 9000\033[0m\n");
    printf("\033[1;34mA High-Tech Calculator for the Digital Underworld\033[0m\n");
    printf("\033[1;37m----------------------------------------------\n");

    while (running) {
        display_menu();
        printf("\033[1;33mEnter your choice (or 'q' to quit): \033[0m");
        
        // Clear buffer and read operator input
        clear_buffer();
        if (scanf(" %c", &operator) != 1) {
            printf("\033[1;31mInvalid input.\033[0m\n");
            continue;
        }

        if (operator == 'q') {
            running = 0;
            printf("\033[1;35mShutting down the Calculatron. Have a safe journey!\033[0m\n");
            break;
        }

        printf("\033[1;33mEnter the first number: \033[0m");
        if (scanf("%lf", &num1) != 1) {
            printf("\033[1;31mInvalid number.\033[0m\n");
            clear_buffer();
            continue;
        }

        printf("\033[1;33mEnter the second number: \033[0m");
        if (scanf("%lf", &num2) != 1) {
            printf("\033[1;31mInvalid number.\033[0m\n");
            clear_buffer();
            continue;
        }

        result = calculate(operator, num1, num2);
        if (!isnan(result)) {
            printf("\033[1;35mResult: \033[0m\033[1;36m%.2f\033[0m\n", result);
        }

        printf("\033[1;37m----------------------------------------------\n");
    }

    return 0;
}

// Function to display the menu of operations
void display_menu() {
    printf("\033[1;32mAvailable operations:\n");
    printf("\t +   : Addition\n");
    printf("\t -   : Subtraction\n");
    printf("\t *   : Multiplication\n");
    printf("\t /   : Division\n");
    printf("\t ^   : Power\n");
    printf("\t s   : Square Root\n");
    printf("\033[0m");
}

// Function to calculate the operation
double calculate(char operator, double num1, double num2) {
    switch (operator) {
        case '+': return num1 + num2;
        case '-': return num1 - num2;
        case '*': return num1 * num2;
        case '/':
            if (num2 == 0) {
                printf("\033[1;31mError: Division by zero.\033[0m\n");
                return NAN;
            }
            return num1 / num2;
        case '^': return pow(num1, num2);
        case 's':
            if (num1 < 0) {
                printf("\033[1;31mError: Cannot compute square root of a negative number.\033[0m\n");
                return NAN;
            }
            return sqrt(num1);
        default:
            printf("\033[1;31mInvalid operator!\033[0m\n");
            return NAN;
    }
}

// Function to clear the input buffer
void clear_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}