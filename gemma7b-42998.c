//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024

typedef struct Calculator {
    double accumulator;
    char operator;
    double operand;
    struct Calculator* next;
} Calculator;

Calculator* createCalculator() {
    return malloc(sizeof(Calculator));
}

void calculate(Calculator* calculator) {
    switch (calculator->operator) {
        case '+':
            calculator->accumulator += calculator->operand;
            break;
        case '-':
            calculator->accumulator -= calculator->operand;
            break;
        case '*':
            calculator->accumulator *= calculator->operand;
            break;
        case '/':
            if (calculator->operand == 0) {
                printf("Cannot divide by zero\n");
                return;
            }
            calculator->accumulator /= calculator->operand;
            break;
        case '^':
            calculator->accumulator = pow(calculator->accumulator, calculator->operand);
            break;
        default:
            printf("Invalid operator\n");
            return;
    }

    calculator->accumulator = round(calculator->accumulator);
    printf("%f\n", calculator->accumulator);
}

int main() {
    char buffer[MAX_BUFFER_SIZE];
    Calculator* head = NULL;

    printf("Enter an expression: ");
    scanf("%s", buffer);

    // Parse the expression and create a linked list of calculators
    char* token = strtok(buffer, " ");
    while (token) {
        Calculator* calculator = createCalculator();
        calculator->accumulator = atof(token);
        token = strtok(NULL, " ");
        calculator->operator = token[0];
        calculator->operand = atof(token);
        calculator->next = head;
        head = calculator;
    }

    // Calculate the expression
    calculate(head);

    return 0;
}