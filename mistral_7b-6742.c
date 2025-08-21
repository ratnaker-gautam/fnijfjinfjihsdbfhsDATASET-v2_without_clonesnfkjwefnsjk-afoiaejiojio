//MISTRAL-7B DATASET v1.0 Category: Cat Language Translator ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char symbol;
    int priority;
} Token;

Token tokens[100];
int top = -1;

void push(Token token) {
    tokens[++top] = token;
}

Token pop() {
    return tokens[top--];
}

int prec(char op) {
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

void eat(char expected) {
    if (top >= 0 && tokens[top].symbol == expected) {
        top--;
    } else {
        fprintf(stderr, "Error: Unexpected symbol: %c\n", tokens[top].symbol);
        exit(1);
    }
}

void match(char expected) {
    if (top >= 0 && tokens[top].symbol == expected) {
        top--;
    } else {
        printf("Error: Expected %c but found %c\n", expected, tokens[top].symbol);
        exit(1);
    }
}

void expression() {
    term();
    while (top > -1 && (prec(tokens[top].symbol) <= prec('+'))) {
        char op = tokens[top].symbol;
        top--;
        term();
        switch (op) {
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
            case '^':
                printf(" ^ ");
                break;
        }
    }
}

void term() {
    factor();
    while (top > -1 && (prec(tokens[top].symbol) <= prec('*'))) {
        char op = tokens[top].symbol;
        top--;
        factor();
        switch (op) {
            case '*':
                printf(" * ");
                break;
            case '/':
                printf(" / ");
                break;
        }
    }
}

void factor() {
    char c = getchar();

    if (c == '(') {
        eat('(');
        expression();
        eat(')');
    } else if (isdigit(c)) {
        int num = 0;
        while (isdigit(c)) {
            num = num * 10 + (c - '0');
            c = getchar();
        }
        ungetc(c, stdin);
        printf("%d ", num);
    } else if (strchr("+-*/^", c)) {
        push((Token){c, prec(c)});
    } else {
        ungetc(c, stdin);
        factor();
    }
}

void program() {
    char c;
    while ((c = getchar()) != EOF) {
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
            push((Token){c, prec(c)});
        } else if (isalnum(c)) {
            push((Token){c, -1});
        } else {
            ungetc(c, stdin);
            expression();
            putchar('\n');
        }
    }

    while (top > -1) {
        char op = tokens[top].symbol;
        top--;

        if (prec(op) == -1) {
            fprintf(stderr, "Error: Unexpected character: %c\n", op);
            exit(1);
        }

        printf(" %c ", op);
    }
}

int main() {
    program();
    return 0;
}