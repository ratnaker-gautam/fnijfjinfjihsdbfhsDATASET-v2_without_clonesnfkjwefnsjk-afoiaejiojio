//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_SIZE 100

char input[MAX_SIZE]; // input string
int top = -1; // top of the stack
double stack[MAX_SIZE]; // stack array

void push(double value) {
    if (top >= MAX_SIZE - 1) {
        printf("Error: Stack overflow\n");
        exit(1);
    }
    stack[++top] = value;
}

double pop() {
    if (top < 0) {
        printf("Error: Stack underflow\n");
        exit(1);
    }
    return stack[top--];
}

int is_operator(char c) {
    switch (c) {
        case '+':
        case '-':
        case '*':
        case '/':
        case '^':
            return 1;
        default:
            return 0;
    }
}

int is_digit(char c) {
    if (c >= '0' && c <= '9') {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    printf("Welcome to the Scientific Calculator\n");

    while (1) {
        printf("Enter an expression or type 'q' to quit: ");
        fgets(input, MAX_SIZE, stdin);

        char *token = strtok(input, " ");
        while (token!= NULL) {
            if (is_digit(token[0])) {
                push(atof(token));
            } else if (is_operator(token[0])) {
                double right = pop();
                double left = pop();
                switch (token[0]) {
                    case '+':
                        push(left + right);
                        break;
                    case '-':
                        push(left - right);
                        break;
                    case '*':
                        push(left * right);
                        break;
                    case '/':
                        push(left / right);
                        break;
                    case '^':
                        push(pow(left, right));
                        break;
                    default:
                        printf("Error: Invalid operator\n");
                }
            } else {
                printf("Error: Invalid character\n");
            }
            token = strtok(NULL, " ");
        }
    }

    return 0;
}