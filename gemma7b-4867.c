//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HISTORY 10

typedef struct HistoryEntry {
    double value;
    struct HistoryEntry* next;
} HistoryEntry;

HistoryEntry* history = NULL;

void addToHistory(double value) {
    HistoryEntry* newEntry = malloc(sizeof(HistoryEntry));
    newEntry->value = value;
    newEntry->next = history;
    history = newEntry;

    if (history->next != NULL && history->next->value == value) {
        history = history->next;
    }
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
            if (num2 == 0) {
                return -1;
            }
            return num1 / num2;
        case '^':
            return pow(num1, num2);
        default:
            return -1;
    }
}

int main() {
    char operator;
    double num1, num2, result;

    printf("Enter operator (+, -, *, /, %, ^): ");
    scanf("%c", &operator);

    printf("Enter first number: ");
    scanf("%lf", &num1);

    printf("Enter second number: ");
    scanf("%lf", &num2);

    result = calculate(operator, num1, num2);

    if (result == -1) {
        printf("Error!\n");
    } else {
        addToHistory(result);
        printf("Result: %.2lf\n", result);
    }

    return 0;
}