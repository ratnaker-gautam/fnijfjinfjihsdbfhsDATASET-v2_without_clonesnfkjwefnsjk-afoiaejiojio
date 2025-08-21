//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_HISTORY 10

typedef struct HistoryEntry {
    char operator;
    double operand;
    struct HistoryEntry* next;
} HistoryEntry;

HistoryEntry* history = NULL;

void addToHistory(char operator, double operand) {
    HistoryEntry* newEntry = malloc(sizeof(HistoryEntry));
    newEntry->operator = operator;
    newEntry->operand = operand;
    newEntry->next = history;
    history = newEntry;
}

double calculate(char operator, double operand) {
    switch (operator) {
        case '+':
            return operand + 10;
        case '-':
            return operand - 10;
        case '*':
            return operand * 10;
        case '/':
            return operand / 10;
        case '^':
            return pow(operand, 2);
        default:
            return 0;
    }
}

int main() {
    char operator;
    double operand;
    double result;

    printf("Enter an operator (+, -, *, /, ^): ");
    scanf("%c", &operator);

    printf("Enter an operand: ");
    scanf("%lf", &operand);

    result = calculate(operator, operand);

    addToHistory(operator, operand);

    printf("The result is: %.2lf\n", result);

    return 0;
}