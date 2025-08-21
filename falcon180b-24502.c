//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>

#define MAX_SIZE 100

char input[MAX_SIZE];
int index = 0;

void push(char c) {
    if (index >= MAX_SIZE) {
        printf("Error: Stack Overflow\n");
        exit(1);
    }
    input[index++] = c;
}

char pop() {
    if (index == 0) {
        printf("Error: Stack Underflow\n");
        exit(1);
    }
    return input[--index];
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

int precedence(char op) {
    switch (op) {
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

void infix_to_postfix(char *infix) {
    char *postfix = (char *) malloc(sizeof(char) * (strlen(infix) + 1));
    int i = 0, j = 0;
    push('(');
    for (i = 0; infix[i]!= '\0'; i++) {
        if (isdigit(infix[i])) {
            postfix[j++] = infix[i];
        } else if (is_operator(infix[i])) {
            while (precedence(infix[i]) <= precedence(pop()))
                postfix[j++] = pop();
            push(infix[i]);
        }
    }
    while (!is_empty()) {
        postfix[j++] = pop();
    }
    postfix[j] = '\0';
    printf("Postfix expression: %s\n", postfix);
    free(postfix);
}

int is_empty() {
    return (index == 0);
}

int main() {
    char infix[MAX_SIZE];
    printf("Enter an infix expression: ");
    scanf("%s", infix);
    infix_to_postfix(infix);
    return 0;
}