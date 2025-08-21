//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LEN 100
#define MAX_NUM 100

char input[MAX_LEN];
int stack[MAX_NUM];
int top = -1;
int curr_num = 0;
int curr_op = 0;

void push(int num) {
    if (top >= MAX_NUM - 1) {
        printf("Stack overflow\n");
        exit(1);
    }
    stack[++top] = num;
}

int pop() {
    if (top < 0) {
        printf("Stack underflow\n");
        exit(1);
    }
    return stack[top--];
}

int evaluate(char* expr) {
    int i = 0;
    while (expr[i]) {
        if (isdigit(expr[i])) {
            curr_num = curr_num * 10 + (expr[i] - '0');
        } else if (expr[i] == '+' || expr[i] == '-' || expr[i] == '*' || expr[i] == '/') {
            push(curr_num);
            curr_num = 0;
            curr_op = expr[i];
        } else if (expr[i] == '(') {
            push(curr_num);
            curr_num = 0;
        } else if (expr[i] == ')') {
            while (curr_op!= '(') {
                int op2 = pop();
                int op1 = pop();
                push(op1 + op2);
            }
        }
        i++;
    }
    while (curr_op!= '\0') {
        int op2 = pop();
        int op1 = pop();
        push(op1 + op2);
    }
    return pop();
}

int main() {
    printf("Enter an expression: ");
    fgets(input, MAX_LEN, stdin);
    input[strcspn(input, "\n")] = '\0';
    int result = evaluate(input);
    printf("Result: %d\n", result);
    return 0;
}