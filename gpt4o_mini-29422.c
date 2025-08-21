//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOKEN_LEN 100
#define MAX_STACK_SIZE 100

typedef enum {
    T_IDENTIFIER,
    T_NUMBER,
    T_OPERATOR,
    T_KEYWORD,
    T_SEPARATOR,
    T_UNKNOWN,
    T_EOF
} TokenType;

typedef struct {
    TokenType type;
    char value[MAX_TOKEN_LEN];
} Token;

typedef struct {
    Token tokens[MAX_STACK_SIZE];
    int top;
} TokenStack;

TokenStack stack;

void initializeStack() {
    stack.top = -1;
}

int isFull() {
    return stack.top == MAX_STACK_SIZE - 1;
}

int isEmpty() {
    return stack.top == -1;
}

void push(Token token) {
    if (!isFull()) {
        stack.tokens[++stack.top] = token;
    } else {
        printf("Error: Stack is full!\n");
    }
}

Token pop() {
    if (!isEmpty()) {
        return stack.tokens[stack.top--];
    } else {
        Token errorToken = {T_UNKNOWN, "Error"};
        return errorToken;
    }
}

Token peek() {
    if (!isEmpty()) {
        return stack.tokens[stack.top];
    } else {
        Token errorToken = {T_UNKNOWN, "Error"};
        return errorToken;
    }
}

int isKeyword(const char *word) {
    const char *keywords[] = {"int", "float", "double", "if", "else", "return", "while", "for", "void", "break", NULL};
    
    for (int i = 0; keywords[i] != NULL; i++) {
        if (strcmp(word, keywords[i]) == 0) {
            return 1;  // it is a keyword
        }
    }
    return 0;  // it is not a keyword
}

Token identifyToken(const char *input) {
    Token token;
    if (isdigit(input[0])) {
        token.type = T_NUMBER;
    } else if (isalpha(input[0])) {
        if (isKeyword(input)) {
            token.type = T_KEYWORD;
        } else {
            token.type = T_IDENTIFIER;
        }
    } else if (strchr("+-*/=", input[0])) {
        token.type = T_OPERATOR;
    } else if (strchr("()[]{}", input[0])) {
        token.type = T_SEPARATOR;
    } else {
        token.type = T_UNKNOWN;
    }
    strncpy(token.value, input, MAX_TOKEN_LEN);
    return token;
}

void parseLine(const char *line) {
    char *copy = strdup(line);
    char *tokenStr = strtok(copy, " \t\n");
    
    while (tokenStr) {
        Token token = identifyToken(tokenStr);
        push(token);
        tokenStr = strtok(NULL, " \t\n");
    }
    free(copy);
}

void printStack() {
    printf("Parsed Tokens:\n");
    for (int i = 0; i <= stack.top; i++) {
        printf("Type: %d, Value: %s\n", stack.tokens[i].type, stack.tokens[i].value);
    }
}

int main() {
    initializeStack();
    
    // Sample input lines mimicking a C syntax
    const char *input[] = {
        "int a = 10;",
        "float b = a + 4.5;",
        "if (b > 4) {",
        "    return a * b;",
        "} else {",
        "    break;",
        "}",
        NULL
    };

    for (int i = 0; input[i] != NULL; i++) {
        parseLine(input[i]);
    }

    printStack();

    return 0;
}