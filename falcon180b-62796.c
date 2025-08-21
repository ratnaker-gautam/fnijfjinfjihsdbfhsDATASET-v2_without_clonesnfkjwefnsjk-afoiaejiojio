//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_SIZE 100

char input[MAX_SIZE];
int top = -1;

void push(char c) {
    if (top >= MAX_SIZE - 1) {
        printf("Stack Overflow\n");
        exit(0);
    }
    input[++top] = c;
}

char pop() {
    if (top < 0) {
        printf("Stack Underflow\n");
        exit(0);
    }
    return input[top--];
}

void clear() {
    top = -1;
    memset(input, 0, MAX_SIZE);
}

int is_operator(char c) {
    switch (c) {
        case '+':
        case '-':
        case '*':
        case '/':
        case '^':
        case '(':
        case ')':
            return 1;
        default:
            return 0;
    }
}

int is_digit(char c) {
    if (c >= '0' && c <= '9') {
        return 1;
    }
    return 0;
}

int precedence(char c) {
    switch (c) {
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

void evaluate() {
    int i = 0;
    while (i < strlen(input)) {
        if (is_digit(input[i])) {
            printf("%c", input[i]);
            i++;
        } else if (is_operator(input[i])) {
            while (precedence(pop()) >= precedence(input[i])) {
                printf("%c", pop());
            }
            push(input[i]);
            i++;
        } else if (input[i] == '(') {
            i++;
        } else if (input[i] == ')') {
            while (pop()!= '(') {
                printf("%c", pop());
            }
        }
        i++;
    }
    while (top >= 0) {
        printf("%c", pop());
    }
    printf("\n");
}

int main() {
    char c;
    while ((c = getchar())!= EOF) {
        push(c);
        if (c == '=') {
            evaluate();
            clear();
        }
    }
    return 0;
}