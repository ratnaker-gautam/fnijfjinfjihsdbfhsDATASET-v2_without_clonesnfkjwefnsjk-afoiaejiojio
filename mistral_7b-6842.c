//MISTRAL-7B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LEN 256
#define STACK_SIZE 10

typedef struct {
    double value;
    int is_number;
} StackElement;

StackElement stack[STACK_SIZE];
int top = -1;

char postfix[MAX_LEN];

void push(double value) {
    if (top >= STACK_SIZE - 1) {
        printf("Stack Overflow\n");
        exit(EXIT_FAILURE);
    }
    stack[++top].value = value;
    stack[top].is_number = 1;
}

double pop() {
    if (top < 0) {
        printf("Stack Underflow\n");
        exit(EXIT_FAILURE);
    }
    return stack[top--].value;
}

int precedence(char op) {
    switch (op) {
        case '+':
        case '-':
            return 1;
        case '*':
        case '/':
            return 2;
        case '^':
            return 3;
        default:
            return -1;
    }
}

void calculate_postfix(char *expression) {
    int i = 0;
    double num1, num2;
    while (expression[i] != '\0') {
        if (isdigit(expression[i])) {
            push(strtod(&expression[i], NULL));
        } else if (precedence((char)expression[i]) > -1) {
            num2 = pop();
            num1 = pop();
            switch (expression[i]) {
                case '+':
                    push(num1 + num2);
                    break;
                case '-':
                    push(num1 - num2);
                    break;
                case '*':
                    push(num1 * num2);
                    break;
                case '/':
                    push(num1 / num2);
                    break;
                case '^':
                    push(pow(num1, num2));
                    break;
            }
        } else {
            printf("Invalid Operator: %c\n", expression[i]);
            exit(EXIT_FAILURE);
        }
        i++;
    }
    if (top != 0) {
        printf("Stack has %d elements after processing expression\n", top + 1);
        exit(EXIT_FAILURE);
    }
    printf("Result: %lf\n", stack[0].value);
}

int main() {
    char input[MAX_LEN];

    printf("Enter Postfix Expression: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0';

    strcpy(postfix, input);

    calculate_postfix(postfix);

    return 0;
}