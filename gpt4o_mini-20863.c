//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HISTORY 100

typedef struct {
    char operation[20];
    double operand1;
    double operand2;
    double result;
} HistoryEntry;

HistoryEntry history[MAX_HISTORY];
int history_count = 0;

void add_to_history(const char *operation, double operand1, double operand2, double result) {
    if (history_count < MAX_HISTORY) {
        snprintf(history[history_count].operation, sizeof(history[history_count].operation), "%s", operation);
        history[history_count].operand1 = operand1;
        history[history_count].operand2 = operand2;
        history[history_count].result = result;
        history_count++;
    } else {
        printf("History limit reached. Unable to add more entries.\n");
    }
}

void display_history() {
    printf("\n--- Calculation History ---\n");
    for (int i = 0; i < history_count; i++) {
        printf("%d: %s: %.2f and %.2f = %.2f\n", i + 1, history[i].operation,
               history[i].operand1, history[i].operand2, history[i].result);
    }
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
        printf("Error: Division by zero.\n");
        return NAN;
    }
    return a / b;
}

double power(double base, double exponent) {
    return pow(base, exponent);
}

double square_root(double a) {
    if (a < 0) {
        printf("Error: Cannot calculate square root of a negative number.\n");
        return NAN;
    }
    return sqrt(a);
}

void calculator() {
    int choice;
    double num1, num2, result;

    while (1) {
        printf("\n--- Scientific Calculator ---\n");
        printf("1. Add\n");
        printf("2. Subtract\n");
        printf("3. Multiply\n");
        printf("4. Divide\n");
        printf("5. Power\n");
        printf("6. Square Root\n");
        printf("7. History\n");
        printf("8. Exit\n");
        printf("Select an option: ");
        
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while (getchar() != '\n');  // clear the input buffer
            continue;
        }

        switch (choice) {
            case 1:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = add(num1, num2);
                printf("Result: %.2f\n", result);
                add_to_history("Addition", num1, num2, result);
                break;

            case 2:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = subtract(num1, num2);
                printf("Result: %.2f\n", result);
                add_to_history("Subtraction", num1, num2, result);
                break;

            case 3:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = multiply(num1, num2);
                printf("Result: %.2f\n", result);
                add_to_history("Multiplication", num1, num2, result);
                break;

            case 4:
                printf("Enter two numbers: ");
                scanf("%lf %lf", &num1, &num2);
                result = divide(num1, num2);
                printf("Result: %.2f\n", result);
                add_to_history("Division", num1, num2, result);
                break;

            case 5:
                printf("Enter base and exponent: ");
                scanf("%lf %lf", &num1, &num2);
                result = power(num1, num2);
                printf("Result: %.2f\n", result);
                add_to_history("Power", num1, num2, result);
                break;

            case 6:
                printf("Enter a number: ");
                scanf("%lf", &num1);
                result = square_root(num1);
                printf("Result: %.2f\n", result);
                add_to_history("Square Root", num1, 0, result);
                break;

            case 7:
                display_history();
                break;

            case 8:
                printf("Exiting...\n");
                return;

            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
}

int main() {
    calculator();
    return 0;
}