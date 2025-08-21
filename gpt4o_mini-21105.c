//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LEN 100

typedef struct {
    char operator;
    double value;
} Token;

typedef struct {
    Token tokens[MAX_LEN];
    int size;
} TokenList;

void initialize_token_list(TokenList *list) {
    list->size = 0;
}

void add_token(TokenList *list, char operator, double value) {
    if (list->size < MAX_LEN) {
        list->tokens[list->size].operator = operator;
        list->tokens[list->size].value = value;
        list->size++;
    } else {
        printf("Error: Token list is full!\n");
    }
}

int is_operator(char c) {
    return c == '+' || c == '-';
}

double evaluate(TokenList *list) {
    double result = 0.0;
    for (int i = 0; i < list->size; i++) {
        if (i == 0) {
            result = list->tokens[i].value;
        } else {
            if (list->tokens[i].operator == '+') {
                result += list->tokens[i].value;
            } else if (list->tokens[i].operator == '-') {
                result -= list->tokens[i].value;
            }
        }
    }
    return result;
}

void parse_expression(const char *expression, TokenList *list) {
    const char *ptr = expression;

    char operator = '+';
    double value = 0.0;

    while (*ptr) {
        if (isspace(*ptr)) {
            ptr++;
            continue;
        }

        if (is_operator(*ptr)) {
            add_token(list, operator, value);
            operator = *ptr++;
            value = 0.0;
        } else if (isdigit(*ptr) || *ptr == '.') {
            value = strtod(ptr, (char**)&ptr);
        } else {
            printf("Error: Unexpected character '%c'\n", *ptr);
            return;
        }
    }
    add_token(list, operator, value);
}

int main() {
    TokenList tokenList;
    initialize_token_list(&tokenList);

    char expression[MAX_LEN];
    
    printf("Enter an arithmetic expression (e.g., 3 + 4 - 2): ");
    fgets(expression, MAX_LEN, stdin);
    
    parse_expression(expression, &tokenList);

    double result = evaluate(&tokenList);
    printf("The result of the expression is: %.2f\n", result);

    return 0;
}