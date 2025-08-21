//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HISTORY 100

typedef struct {
    double result[MAX_HISTORY];
    int count;
} History;

void add_to_history(History *h, double value) {
    if (h->count < MAX_HISTORY) {
        h->result[h->count++] = value;
    } else {
        // if history is full, overwrite the oldest entry
        for (int i = 1; i < MAX_HISTORY; i++) {
            h->result[i - 1] = h->result[i];
        }
        h->result[MAX_HISTORY - 1] = value;
    }
}

void print_history(const History *h) {
    printf("\n--- Calculation History ---\n");
    for (int i = 0; i < h->count; i++) {
        printf("%d: %.5f\n", i + 1, h->result[i]);
    }
    printf("----------------------------\n");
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
    if (b != 0) {
        return a / b;
    } else {
        printf("Error: Division by zero!\n");
        return NAN;
    }
}

double power(double base, double exp) {
    return pow(base, exp);
}

double square_root(double a) {
    if (a >= 0) {
        return sqrt(a);
    } else {
        printf("Error: Negative input for square root!\n");
        return NAN;
    }
}

void calculator(History *h) {
    char operator;
    double num1, num2, result;
    while (1) {
        printf("\nEnter calculation (e.g., 5 + 3), or 'h' for history, 'q' to quit: ");
        if (scanf(" %c", &operator) == 1) {
            if (operator == 'q') {
                break;
            } else if (operator == 'h') {
                print_history(h);
                continue;
            } else {
                scanf("%lf %lf", &num1, &num2);
                switch (operator) {
                    case '+':
                        result = add(num1, num2);
                        printf("Result: %.5f\n", result);
                        add_to_history(h, result);
                        break;
                    case '-':
                        result = subtract(num1, num2);
                        printf("Result: %.5f\n", result);
                        add_to_history(h, result);
                        break;
                    case '*':
                        result = multiply(num1, num2);
                        printf("Result: %.5f\n", result);
                        add_to_history(h, result);
                        break;
                    case '/':
                        result = divide(num1, num2);
                        if (!isnan(result)) {
                            printf("Result: %.5f\n", result);
                            add_to_history(h, result);
                        }
                        break;
                    case '^':
                        result = power(num1, num2);
                        printf("Result: %.5f\n", result);
                        add_to_history(h, result);
                        break;
                    default:
                        printf("Invalid operation! Please use +, -, *, /, ^.\n");
                        break;
                }
            }
        } else {
            printf("Invalid input! Please try again.\n");
            // Clear input buffer
            while(getchar() != '\n');
        }
    }
}

int main() {
    History history = { .count = 0 };
    printf("Welcome to the C Scientific Calculator!\n");
    calculator(&history);
    printf("Goodbye!\n");
    return 0;
}