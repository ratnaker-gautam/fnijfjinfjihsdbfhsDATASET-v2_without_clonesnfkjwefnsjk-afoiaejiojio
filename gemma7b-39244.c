//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HISTORY_SIZE 10

typedef struct CalculatorHistory {
    double value;
    struct CalculatorHistory* next;
} CalculatorHistory;

CalculatorHistory* history = NULL;

double calculate(double num1, double num2, char operator) {
    switch (operator) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            if (num2 == 0) {
                printf("Cannot divide by zero\n");
                return 0;
            }
            return num1 / num2;
        case '^':
            return pow(num1, num2);
        default:
            return 0;
    }
}

void addHistory(double value) {
    CalculatorHistory* newHistory = malloc(sizeof(CalculatorHistory));
    newHistory->value = value;
    newHistory->next = history;
    history = newHistory;

    if (history->next != NULL) {
        printf("History: ");
        for (CalculatorHistory* h = history; h; h = h->next) {
            printf("%f ", h->value);
        }
        printf("\n");
    }
}

int main() {
    double num1, num2;
    char operator;

    printf("Enter operator (+, -, *, /, ^): ");
    scanf("%c", &operator);

    printf("Enter first number: ");
    scanf("%lf", &num1);

    printf("Enter second number: ");
    scanf("%lf", &num2);

    double result = calculate(num1, num2, operator);

    addHistory(result);

    printf("Result: %.2lf\n", result);

    return 0;
}