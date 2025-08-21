//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

#define MAX_SIZE 100

char input[MAX_SIZE];
int top = -1;

void push(char c) {
    if (top >= MAX_SIZE - 1) {
        printf("Stack is full\n");
        return;
    }
    top++;
    input[top] = c;
}

char pop() {
    if (top < 0) {
        printf("Stack is empty\n");
        return '\0';
    }
    return input[top--];
}

void clear() {
    top = -1;
}

int is_operator(char c) {
    switch (c) {
        case '+':
        case '-':
        case '*':
        case '/':
            return 1;
        default:
            return 0;
    }
}

int is_digit(char c) {
    if (c >= '0' && c <= '9')
        return 1;
    else
        return 0;
}

int main() {
    printf("Enter an expression: ");
    fgets(input, MAX_SIZE, stdin);
    int i = 0;
    while (input[i]) {
        if (is_digit(input[i])) {
            printf("%c", input[i]);
            i++;
        } else if (is_operator(input[i])) {
            switch (input[i]) {
                case '+':
                    printf(" + ");
                    break;
                case '-':
                    printf(" - ");
                    break;
                case '*':
                    printf(" * ");
                    break;
                case '/':
                    printf(" / ");
                    break;
            }
            i++;
        } else {
            printf("%c", input[i]);
            i++;
        }
    }
    printf("\n");
    return 0;
}