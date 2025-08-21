//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DIGITS 100
#define MAX_STACK_SIZE 100
#define OPERATORS "+-*/^"

typedef struct {
    double value;
    char operator;
} stack_item;

stack_item stack[MAX_STACK_SIZE];
int stack_top = -1;

void push(stack_item item) {
    if (stack_top == MAX_STACK_SIZE - 1) {
        printf("Error: Stack overflow.\n");
        exit(1);
    }
    stack[++stack_top] = item;
}

stack_item pop() {
    if (stack_top == -1) {
        printf("Error: Stack underflow.\n");
        exit(1);
    }
    return stack[stack_top--];
}

int is_operator(char c) {
    return strchr(OPERATORS, c) != NULL;
}

double operate(double a, double b, char operator) {
    switch (operator) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        case '^': return pow(a, b);
    }
    printf("Error: Invalid operator.\n");
    exit(1);
}

int main() {
    char input[MAX_DIGITS + 1];
    printf("Enter a mathematical expression: ");
    fgets(input, sizeof(input), stdin);

    int i = 0;
    while (input[i] != '\0') {
        if (isdigit(input[i])) {
            double number = 0;
            while (isdigit(input[i])) {
                number = number * 10 + input[i] - '0';
                i++;
            }
            push((stack_item){number, '\0'});
        } else if (is_operator(input[i])) {
            stack_item item1 = pop();
            stack_item item2 = pop();
            push((stack_item){operate(item2.value, item1.value, input[i]), '\0'});
            i++;
        } else {
            i++;
        }
    }

    if (stack_top != 0) {
        printf("Error: Invalid expression.\n");
        exit(1);
    }

    printf("Result: %g\n", stack[0].value);
    return 0;
}