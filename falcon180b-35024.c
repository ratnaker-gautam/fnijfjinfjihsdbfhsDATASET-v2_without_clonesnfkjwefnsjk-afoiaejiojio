//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_TOKENS 100
#define MAX_STRING_SIZE 1000

char *tokens[MAX_TOKENS];
int num_tokens;

char input_string[MAX_STRING_SIZE];
int input_index;

void add_token(char *token) {
    if (num_tokens >= MAX_TOKENS) {
        printf("Error: Too many tokens.\n");
        exit(1);
    }
    tokens[num_tokens++] = token;
}

char *next_token() {
    char *token = strtok(input_string, " ");
    if (token == NULL) {
        return NULL;
    }
    return token;
}

double evaluate_expression() {
    double result = 0;
    char *token = next_token();
    while (token!= NULL) {
        if (isdigit(token[0])) {
            result += atof(token);
        } else {
            switch (token[0]) {
                case '+':
                    result += evaluate_expression();
                    break;
                case '-':
                    result -= evaluate_expression();
                    break;
                case '*':
                    result *= evaluate_expression();
                    break;
                case '/':
                    result /= evaluate_expression();
                    break;
                case '^':
                    result = pow(result, evaluate_expression());
                    break;
                default:
                    printf("Error: Invalid operator '%s'.\n", token);
                    exit(1);
            }
        }
        token = next_token();
    }
    return result;
}

int main() {
    printf("Enter an expression: ");
    fgets(input_string, MAX_STRING_SIZE, stdin);
    input_index = 0;
    num_tokens = 0;
    while (input_index < strlen(input_string)) {
        char c = input_string[input_index++];
        if (isspace(c)) {
            continue;
        }
        add_token(&input_string[input_index - 1]);
    }
    double result = evaluate_expression();
    printf("Result: %f\n", result);
    return 0;
}