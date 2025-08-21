//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: expert-level
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define MAX_STACK_SIZE 100

typedef struct {
    double value;
    char *op;
} stack_item;

stack_item stack[MAX_STACK_SIZE];
int stack_size = 0;

void push(double value, char *op) {
    if (stack_size == MAX_STACK_SIZE) {
        fprintf(stderr, "Error: stack overflow\n");
        exit(1);
    }
    stack[stack_size].value = value;
    stack[stack_size].op = op;
    stack_size++;
}

double pop() {
    if (stack_size == 0) {
        fprintf(stderr, "Error: stack underflow\n");
        exit(1);
    }
    stack_size--;
    return stack[stack_size].value;
}

char *pop_op() {
    if (stack_size == 0) {
        fprintf(stderr, "Error: stack underflow\n");
        exit(1);
    }
    stack_size--;
    return stack[stack_size].op;
}

int is_operator(char *s) {
    return strcmp(s, "+") == 0 || strcmp(s, "-") == 0 || strcmp(s, "*") == 0 || strcmp(s, "/") == 0;
}

int main() {
    char *input = NULL;
    size_t len = 0;
    while (getline(&input, &len, stdin) != -1) {
        char *token = strtok(input, " ");
        while (token != NULL) {
            if (is_operator(token)) {
                double op1 = pop();
                double op2 = pop();
                double result;
                if (strcmp(token, "+") == 0) {
                    result = op1 + op2;
                } else if (strcmp(token, "-") == 0) {
                    result = op1 - op2;
                } else if (strcmp(token, "*") == 0) {
                    result = op1 * op2;
                } else if (strcmp(token, "/") == 0) {
                    if (op2 == 0) {
                        fprintf(stderr, "Error: division by zero\n");
                        exit(1);
                    }
                    result = op1 / op2;
                }
                push(result, token);
            } else {
                push(atof(token), token);
            }
            token = strtok(NULL, " ");
        }
        printf("%.6f\n", pop());
        free(input);
    }
    return 0;
}