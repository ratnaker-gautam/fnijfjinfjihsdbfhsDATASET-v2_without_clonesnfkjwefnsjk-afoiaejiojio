//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

char *infix_to_postfix(char *infix) {
    char *postfix = malloc(strlen(infix) * 2);
    int i = 0, j = 0, k = 0;
    char *token = strtok(infix, " ");

    while (token!= NULL) {
        if (isdigit(token[0])) {
            postfix[j++] = token[0];
        } else {
            while ((!isdigit(token[0])) && (token[0]!= '(') && (token[0]!= ')')) {
                postfix[j++] = token[0];
                token = strtok(NULL, " ");
            }
            if (isdigit(token[0])) {
                postfix[j++] = token[0];
            } else if (token[0] == '(') {
                postfix[j++] = '(';
            } else {
                postfix[j++] = ')';
            }
        }
        token = strtok(NULL, " ");
    }
    postfix[j] = '\0';
    return postfix;
}

double evaluate_postfix(char *postfix) {
    double num1, num2, result = 0;
    char *token = strtok(postfix, " ");

    while (token!= NULL) {
        if (isdigit(token[0])) {
            result += atof(token);
        } else {
            num1 = result;
            num2 = atof(token);

            switch (token[0]) {
                case '+':
                    result = num1 + num2;
                    break;
                case '-':
                    result = num1 - num2;
                    break;
                case '*':
                    result = num1 * num2;
                    break;
                case '/':
                    result = num1 / num2;
                    break;
            }
        }
        token = strtok(NULL, " ");
    }

    return result;
}

int main() {
    char *infix = "3 + 5 * ( 2 - 1 )";
    char *postfix = infix_to_postfix(infix);
    double result = evaluate_postfix(postfix);

    printf("Infix: %s\n", infix);
    printf("Postfix: %s\n", postfix);
    printf("Result: %.2f\n", result);

    return 0;
}