//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_LEN 1024

typedef enum {
    TOK_IDENTIFIER,
    TOK_NUMBER,
    TOK_STRING,
    TOK_OPERATOR,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_LBRACKET,
    TOK_RBRACKET,
    TOK_SEMICOLON,
    TOK_KEYWORD
} TokType;

typedef struct {
    TokType type;
    char *text;
} Tok;

void lex(char *str, Tok *toks) {
    char *p = str;
    char c;

    while ((c = *p++) != 0) {
        if (c == ' ' || c == '\t' || c == '\r' || c == '\n') {
            continue;
        }

        switch (c) {
            case '(':
                toks[0].type = TOK_LPAREN;
                break;
            case ')':
                toks[0].type = TOK_RPAREN;
                break;
            case '{':
                toks[0].type = TOK_LBRACKET;
                break;
            case '}':
                toks[0].type = TOK_RBRACKET;
                break;
            case ';':
                toks[0].type = TOK_SEMICOLON;
                break;
            default:
                if (isdigit(c)) {
                    toks[0].type = TOK_NUMBER;
                } else if (iscntrl(c)) {
                    toks[0].type = TOK_KEYWORD;
                } else {
                    toks[0].type = TOK_IDENTIFIER;
                }
                break;
        }

        toks[0].text = p - 1;
    }
}

int parse(char *str) {
    Tok toks[10];
    int i = 0;

    lex(str, toks);

    if (toks[0].type == TOK_IDENTIFIER && strcmp(toks[0].text, "main") == 0) {
        i++;
    } else {
        printf("Syntax error: missing 'main' function\n");
        return 1;
    }

    if (toks[1].type == TOK_LPAREN) {
        i++;
    } else {
        printf("Syntax error: missing '('\n");
        return 1;
    }

    if (toks[2].type == TOK_RPAREN) {
        i++;
    } else {
        printf("Syntax error: missing ')'");
        return 1;
    }

    if (toks[3].type == TOK_STRING) {
        i++;
    } else {
        printf("Syntax error: missing string literal");
        return 1;
    }

    if (toks[4].type == TOK_SEMICOLON) {
        i++;
    } else {
        printf("Syntax error: missing ';'");
        return 1;
    }

    return i;
}

int main(void) {
    char str[] = "int main() { return 0; }";
    int errors = parse(str);

    if (errors == 0) {
        printf("Parsing succeeded\n");
    } else {
        printf("Parsing failed with %d errors\n", errors);
    }

    return 0;
}