//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HISTORY_SIZE 10

typedef struct CalculatorHistoryItem {
    double value;
    char operator;
} CalculatorHistoryItem;

CalculatorHistoryItem history[MAX_HISTORY_SIZE];
int historyIndex = 0;

void addToHistory(double value, char operator) {
    if (historyIndex >= MAX_HISTORY_SIZE) {
        historyIndex = 0;
    }

    history[historyIndex].value = value;
    history[historyIndex].operator = operator;
    historyIndex++;
}

double calculate(char operator, double num1, double num2) {
    switch (operator) {
        case '+':
            return num1 + num2;
        case '-':
            return num1 - num2;
        case '*':
            return num1 * num2;
        case '/':
            return num1 / num2;
        case '^':
            return pow(num1, num2);
        default:
            return 0;
    }
}

int main() {
    char operator;
    double num1, num2, result;

    printf("Welcome to the Scientific Calculator!\n");

    // Loop until the user enters 'q'
    while (1) {
        printf("Enter an operator (+, -, *, /, ^, q): ");
        scanf("%c", &operator);

        if (operator == 'q') {
            break;
        }

        printf("Enter the first number: ");
        scanf("%lf", &num1);

        printf("Enter the second number: ");
        scanf("%lf", &num2);

        result = calculate(operator, num1, num2);

        addToHistory(result, operator);

        printf("The result is: %.2lf\n", result);
    }

    printf("Thank you for using the Scientific Calculator!\n");

    return 0;
}