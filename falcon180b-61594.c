//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    char *name;
    int (*func)(int, int);
} operation;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

int multiply(int a, int b) {
    return a * b;
}

int divide(int a, int b) {
    if (b == 0) {
        return 0;
    }
    return a / b;
}

int power(int a, int b) {
    return pow(a, b);
}

operation operations[] = {
    {"+", add},
    {"-", subtract},
    {"*", multiply},
    {"/", divide},
    {"^", power}
};

int num_operations() {
    return sizeof(operations) / sizeof(operation);
}

void print_operations() {
    printf("Available operations:\n");
    for (int i = 0; i < num_operations(); i++) {
        printf("%s\n", operations[i].name);
    }
}

int main() {
    char input[MAX_LENGTH];
    char *token;
    int num1, num2, result;
    int operation_index;

    print_operations();

    while (fgets(input, MAX_LENGTH, stdin)!= NULL) {
        token = strtok(input, " ");
        if (isdigit(token[0])) {
            num1 = atoi(token);
        } else {
            for (int i = 0; i < num_operations(); i++) {
                if (strcmp(token, operations[i].name) == 0) {
                    operation_index = i;
                    break;
                }
            }
        }

        token = strtok(NULL, " ");
        if (isdigit(token[0])) {
            num2 = atoi(token);
        } else {
            printf("Invalid input\n");
            continue;
        }

        result = operations[operation_index].func(num1, num2);
        printf("%d %s %d = %d\n", num1, token, num2, result);
    }

    return 0;
}