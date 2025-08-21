//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OPERATIONS 10
#define MAX_NUMBERS 10

typedef struct {
    char operation;
    int num1, num2;
} operation_t;

operation_t operations[MAX_OPERATIONS];
int num_operations = 0;

void add_operation(char op, int num1, int num2) {
    operations[num_operations] = (operation_t) { op, num1, num2 };
    num_operations++;
}

void evaluate_expressions() {
    int result = 0;
    for (int i = 0; i < num_operations; i++) {
        char op = operations[i].operation;
        int num1 = operations[i].num1;
        int num2 = operations[i].num2;

        switch (op) {
            case '+':
                result += num1 + num2;
                break;
            case '-':
                result -= num1 - num2;
                break;
            case '*':
                result *= num1 * num2;
                break;
            case '/':
                result /= num1 / num2;
                break;
            default:
                break;
        }
    }
    printf("Result: %d\n", result);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_OPERATIONS; i++) {
        char op = '+';
        int num1 = rand() % 10;
        int num2 = rand() % 10;
        add_operation(op, num1, num2);
    }

    evaluate_expressions();

    return 0;
}