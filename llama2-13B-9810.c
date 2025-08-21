//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_OPERATIONS 1000
#define MAX_NUMBERS 100

typedef struct operation {
    char op;
    int num1, num2;
} operation;

typedef struct {
    operation operations[MAX_OPERATIONS];
    int numOperations;
} scalable_arithm;

void add_operation(scalable_arithm *a, char op, int num1, int num2);
void execute_operations(scalable_arithm *a);

int main() {
    scalable_arithm a;
    a.numOperations = 0;

    // Generate some random operations
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        char op = '+';
        int num1 = rand() % 100;
        int num2 = rand() % 100;
        add_operation(&a, op, num1, num2);
    }

    execute_operations(&a);

    // Print the result
    for (int i = 0; i < a.numOperations; i++) {
        printf("%c %d %d = %d\n", a.operations[i].op, a.operations[i].num1, a.operations[i].num2, a.operations[i].num1 + a.operations[i].num2);
    }

    return 0;
}

void add_operation(scalable_arithm *a, char op, int num1, int num2) {
    operation o;
    o.op = op;
    o.num1 = num1;
    o.num2 = num2;
    a->operations[a->numOperations++] = o;
}

void execute_operations(scalable_arithm *a) {
    for (int i = 0; i < a->numOperations; i++) {
        char op = a->operations[i].op;
        int num1 = a->operations[i].num1;
        int num2 = a->operations[i].num2;
        switch (op) {
            case '+':
                num1 += num2;
                break;
            case '-':
                num1 -= num2;
                break;
            case '*':
                num1 *= num2;
                break;
            case '/':
                num1 /= num2;
                break;
        }
    }
}