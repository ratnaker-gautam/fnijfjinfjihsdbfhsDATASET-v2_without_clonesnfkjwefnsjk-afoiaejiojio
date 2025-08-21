//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_INTEGER 1000000
#define MAX_OPERATIONS 10

typedef struct {
    int num1, num2, result;
    char operation;
} operation;

operation operations[MAX_OPERATIONS];
int num_operations = 0;

void add_operation(char op, int num1, int num2) {
    operations[num_operations].operation = op;
    operations[num_operations].num1 = num1;
    operations[num_operations].num2 = num2;
    num_operations++;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_OPERATIONS; i++) {
        char op = '+';
        int num1 = rand() % MAX_INTEGER;
        int num2 = rand() % MAX_INTEGER;

        add_operation(op, num1, num2);
    }

    for (int i = 0; i < num_operations; i++) {
        char op = operations[i].operation;
        int num1 = operations[i].num1;
        int num2 = operations[i].num2;

        switch (op) {
            case '+':
                printf("%d + %d = %d\n", num1, num2, num1 + num2);
                break;
            case '-':
                printf("%d - %d = %d\n", num1, num2, num1 - num2);
                break;
            case '*':
                printf("%d * %d = %d\n", num1, num2, num1 * num2);
                break;
            case '/':
                printf("%d / %d = %d\n", num1, num2, num1 / num2);
                break;
            case '%':
                printf("%d %c %d = %d\n", num1, op, num2, num1 % num2);
                break;
        }
    }

    return 0;
}