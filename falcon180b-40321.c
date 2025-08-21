//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_OPERATORS 5

int numbers[MAX_NUMBERS];
char operators[MAX_OPERATORS];
int num_operators;

void generate_numbers() {
    srand(time(0));
    for (int i = 0; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }
}

void generate_operators() {
    char operators_list[] = "+-*/";
    for (int i = 0; i < MAX_OPERATORS; i++) {
        operators[i] = operators_list[rand() % 4];
    }
    num_operators = rand() % 5 + 1;
}

int evaluate_expression(int left, int right, char op) {
    switch (op) {
        case '+':
            return left + right;
        case '-':
            return left - right;
        case '*':
            return left * right;
        case '/':
            return left / right;
        default:
            return 0;
    }
}

int main() {
    generate_numbers();
    generate_operators();

    int result = 0;
    for (int i = 0; i < num_operators; i++) {
        int num1 = numbers[rand() % MAX_NUMBERS];
        int num2 = numbers[rand() % MAX_NUMBERS];
        char op = operators[i];
        result = evaluate_expression(num1, num2, op);
    }

    printf("Result: %d\n", result);

    return 0;
}