//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to hold the calculator state
typedef struct {
    double operand1;
    double operand2;
    char operator;
} Calculator;

// Function prototypes
void display_menu();
void perform_operation(Calculator* calc);
void add(Calculator* calc);
void subtract(Calculator* calc);
void multiply(Calculator* calc);
void divide(Calculator* calc);
void power(Calculator* calc);
void calculate_square_root(Calculator* calc);
void clear_calculator(Calculator* calc);

// Main Entry Point
int main() {
    Calculator calc;
    char continue_calculating;

    do {
        clear_calculator(&calc);
        display_menu();
        printf("Enter your operator: ");
        scanf(" %c", &calc.operator);

        if (calc.operator == 'q') {
            break;
        }

        printf("Enter first operand: ");
        scanf("%lf", &calc.operand1);
        printf("Enter second operand: ");
        scanf("%lf", &calc.operand2);

        perform_operation(&calc);

        printf("Do you want to perform another calculation? (y/n): ");
        scanf(" %c", &continue_calculating);

    } while (continue_calculating == 'y');

    printf("Exiting the calculator. Thank you!\n");
    return 0;
}

// Function to clear calculator state
void clear_calculator(Calculator* calc) {
    calc->operand1 = 0;
    calc->operand2 = 0;
    calc->operator = ' ';
}

// Function to display the menu
void display_menu() {
    printf("\n****************** Calculator ******************\n");
    printf("Operators:\n");
    printf(" + : Addition\n");
    printf(" - : Subtraction\n");
    printf(" * : Multiplication\n");
    printf(" / : Division\n");
    printf(" ^ : Power\n");
    printf(" s : Square Root (only the first operand)\n");
    printf(" q : Quit\n");
    printf("***********************************************\n");
}

// Function to perform the appropriate operation
void perform_operation(Calculator* calc) {
    switch (calc->operator) {
        case '+':
            add(calc);
            break;
        case '-':
            subtract(calc);
            break;
        case '*':
            multiply(calc);
            break;
        case '/':
            divide(calc);
            break;
        case '^':
            power(calc);
            break;
        case 's':
            calculate_square_root(calc);
            break;
        default:
            printf("Invalid operator! Please try again.\n");
            break;
    }
}

// Addition function
void add(Calculator* calc) {
    double result = calc->operand1 + calc->operand2;
    printf("Result: %.2lf + %.2lf = %.2lf\n", calc->operand1, calc->operand2, result);
}

// Subtraction function
void subtract(Calculator* calc) {
    double result = calc->operand1 - calc->operand2;
    printf("Result: %.2lf - %.2lf = %.2lf\n", calc->operand1, calc->operand2, result);
}

// Multiplication function
void multiply(Calculator* calc) {
    double result = calc->operand1 * calc->operand2;
    printf("Result: %.2lf * %.2lf = %.2lf\n", calc->operand1, calc->operand2, result);
}

// Division function
void divide(Calculator* calc) {
    if (calc->operand2 == 0) {
        printf("Error: Division by zero is undefined!\n");
    } else {
        double result = calc->operand1 / calc->operand2;
        printf("Result: %.2lf / %.2lf = %.2lf\n", calc->operand1, calc->operand2, result);
    }
}

// Power function
void power(Calculator* calc) {
    double result = pow(calc->operand1, calc->operand2);
    printf("Result: %.2lf ^ %.2lf = %.2lf\n", calc->operand1, calc->operand2, result);
}

// Square root function
void calculate_square_root(Calculator* calc) {
    if (calc->operand1 < 0) {
        printf("Error: Cannot compute the square root of a negative number.\n");
    } else {
        double result = sqrt(calc->operand1);
        printf("Result: sqrt(%.2lf) = %.2lf\n", calc->operand1, result);
    }
}