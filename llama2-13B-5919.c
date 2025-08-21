//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Token types
#define TOKEN_IDENTIFIER 1
#define TOKEN_KEYWORD 2
#define TOKEN_NUMBER 3
#define TOKEN_STRING 4
#define TOKEN_OPERATOR 5

// Token values
#define IDENTIFIER_INT 100
#define IDENTIFIER_FLOAT 101
#define IDENTIFIER_CHAR 102
#define IDENTIFIER_BOOL 103

// Lexical analysis function
int lex(char *s) {
    int i, len;
    for (i = 0, len = strlen(s); i < len; i++) {
        if (s[i] == ' ') {
            continue;
        }
        switch (s[i]) {
            case '0': case '1': case '2': case '3': case '4':
            case '5': case '6': case '7': case '8': case '9':
                return TOKEN_NUMBER;
            case 'a': case 'b': case 'c': case 'd':
            case 'e': case 'f': case 'g': case 'h':
                return TOKEN_IDENTIFIER;
            case '\"':
                return TOKEN_STRING;
            case '(':
                return TOKEN_OPERATOR;
            default:
                return TOKEN_KEYWORD;
        }
    }
    return TOKEN_IDENTIFIER;
}

// Recursive descent parsing function
void parse(char *s) {
    int token = lex(s);
    switch (token) {
        case TOKEN_IDENTIFIER:
            printf("Identifier: %s\n", s);
            parse(s + strlen(s) - 1);
            break;
        case TOKEN_KEYWORD:
            printf("Keyword: %s\n", s);
            break;
        case TOKEN_NUMBER:
            printf("Number: %s\n", s);
            break;
        case TOKEN_STRING:
            printf("String: %s\n", s);
            break;
        case TOKEN_OPERATOR:
            printf("Operator: %s\n", s);
            parse(s + strlen(s) - 1);
            break;
    }
}

int main() {
    char str[] = "int main() { char a = 'a'; float b = 3.14; bool c = true; }";
    parse(str);
    return 0;
}