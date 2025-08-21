//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    double value;
    char operator;
    struct Calculator* next;
} Calculator;

Calculator* createCalculator(double value, char operator) {
    Calculator* calculator = (Calculator*)malloc(sizeof(Calculator));
    calculator->value = value;
    calculator->operator = operator;
    calculator->next = NULL;
    return calculator;
}

void addCalculator(Calculator* head, double value, char operator) {
    Calculator* calculator = createCalculator(value, operator);
    if (head == NULL) {
        head = calculator;
    } else {
        calculator->next = head;
        head = calculator;
    }
}

double calculateExpression(Calculator* head) {
    double result = head->value;
    while (head->next) {
        switch (head->operator) {
            case '+':
                result += head->next->value;
                break;
            case '-':
                result -= head->next->value;
                break;
            case '*':
                result *= head->next->value;
                break;
            case '/':
                result /= head->next->value;
                break;
            case '^':
                result = pow(result, head->next->value);
                break;
            default:
                break;
        }
        head = head->next;
    }
    return result;
}

int main() {
    char buffer[MAX_BUFFER_SIZE];
    double result;
    Calculator* head = NULL;

    printf("Enter an expression: ");
    fgets(buffer, MAX_BUFFER_SIZE, stdin);

    // Convert the expression into a linked list of calculators
    char* token = strtok(buffer, " ");
    while (token) {
        double value = atof(token);
        char operator = token[0];
        addCalculator(head, value, operator);
        token = strtok(NULL, " ");
    }

    // Calculate the result of the expression
    result = calculateExpression(head);

    // Print the result
    printf("The result of the expression is: %f\n", result);

    return 0;
}