//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 1000

// Function to clear the input buffer
void clear_buffer() {
    char c;
    while ((c = getchar())!= '\n' && c!= EOF) {
        // Do nothing
    }
}

// Function to evaluate the expression
double evaluate_expression(char *expression) {
    double result = 0;
    char *token = strtok(expression, " ");
    while (token!= NULL) {
        if (isdigit(token[0])) {
            result += atof(token);
        } else {
            switch (token[0]) {
                case '+':
                    result += evaluate_expression(token + 1);
                    break;
                case '-':
                    result -= evaluate_expression(token + 1);
                    break;
                case '*':
                    result *= evaluate_expression(token + 1);
                    break;
                case '/':
                    result /= evaluate_expression(token + 1);
                    break;
                case '^':
                    result = pow(result, evaluate_expression(token + 1));
                    break;
                case '(':
                    result += evaluate_expression(token + 1);
                    break;
                default:
                    printf("Invalid operator: %c\n", token[0]);
                    exit(1);
            }
        }
        token = strtok(NULL, " ");
    }
    return result;
}

int main() {
    char input[MAX_LEN];
    char *expression;
    double result;

    printf("Enter an expression: ");
    fgets(input, MAX_LEN, stdin);
    clear_buffer();

    expression = strdup(input);
    result = evaluate_expression(expression);

    printf("Result: %.2f\n", result);

    free(expression);
    return 0;
}