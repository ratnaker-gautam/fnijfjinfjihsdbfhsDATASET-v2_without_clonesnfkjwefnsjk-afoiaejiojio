//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HISTORY 10

typedef struct HistoryEntry {
    double value;
    struct HistoryEntry* next;
} HistoryEntry;

HistoryEntry* history = NULL;

double calculate(char operator, double num1, double num2) {
    double result = 0;
    switch (operator) {
        case '+':
            result = num1 + num2;
            break;
        case '-':
            result = num1 - num2;
            break;
        case '*':
            result = num1 * num2;
            break;
        case '/':
            if (num2 == 0) {
                printf("Cannot divide by zero\n");
                return -1;
            }
            result = num1 / num2;
            break;
        case '^':
            result = pow(num1, num2);
            break;
        default:
            printf("Invalid operator\n");
            return -1;
    }
    HistoryEntry* newEntry = malloc(sizeof(HistoryEntry));
    newEntry->value = result;
    newEntry->next = history;
    history = newEntry;
    return result;
}

int main() {
    char operator;
    double num1, num2, result;

    printf("Enter an operator (+, -, *, /, ^): ");
    scanf("%c", &operator);

    printf("Enter the first number: ");
    scanf("%lf", &num1);

    printf("Enter the second number: ");
    scanf("%lf", &num2);

    result = calculate(operator, num1, num2);

    if (result != -1) {
        printf("The result is: %.2lf\n", result);
    }

    return 0;
}