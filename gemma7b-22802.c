//Gemma-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BUFFER_SIZE 256

typedef struct Calculator {
    char buffer[MAX_BUFFER_SIZE];
    int pos;
    double result;
    double operand;
    char operator;
} Calculator;

void calculate(Calculator *calc) {
    switch (calc->operator) {
        case '+':
            calc->result = calc->operand + calc->result;
            break;
        case '-':
            calc->result = calc->result - calc->operand;
            break;
        case '*':
            calc->result = calc->operand * calc->result;
            break;
        case '/':
            if (calc->operand == 0) {
                printf("Error: division by zero\n");
                return;
            }
            calc->result = calc->result / calc->operand;
            break;
        case '^':
            calc->result = pow(calc->operand, calc->result);
            break;
        default:
            printf("Error: invalid operator\n");
            return;
    }
}

int main() {
    Calculator calc;
    char input[MAX_BUFFER_SIZE];

    printf("Enter an expression: ");
    fgets(input, MAX_BUFFER_SIZE, stdin);

    calc.pos = 0;
    calc.result = 0;
    calc.operand = 0;
    calc.operator = '\0';

    // Parse the input expression
    for (int i = 0; input[i] != '\0'; i++) {
        switch (input[i]) {
            case '0':
            case '1':
            case '2':
            case '3':
            case '4':
            case '5':
            case '6':
            case '7':
            case '8':
            case '9':
                calc.operand = calc.operand * 10 + input[i] - '0';
                break;
            case '.':
                calc.operand = calc.operand * 10 + input[i] - '0';
                calc.operator = '.';
                break;
            case '+':
            case '-':
            case '*':
            case '/':
            case '^':
                calc.operator = input[i];
                break;
            default:
                printf("Error: invalid input\n");
                return;
        }
    }

    calculate(&calc);

    printf("The result is: %.2lf\n", calc.result);

    return 0;
}