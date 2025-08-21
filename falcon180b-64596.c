//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <math.h>
#include <string.h>

#define MAX_LEN 100
#define PI 3.14159265358979323846

int main() {
    char input[MAX_LEN];
    char *token;
    int i, j, len;
    double num1, num2, result;
    char operator;

    printf("Enter an expression in the format 'number operator number' (e.g. '3 + 4'): ");
    fgets(input, MAX_LEN, stdin);

    /* Remove newline character from input */
    len = strlen(input);
    if (input[len - 1] == '\n') {
        input[len - 1] = '\0';
        len--;
    }

    /* Tokenize input */
    token = strtok(input, " ");
    num1 = strtod(token, NULL);

    token = strtok(NULL, " ");
    operator = toupper(token[0]);

    token = strtok(NULL, " ");
    num2 = strtod(token, NULL);

    switch (operator) {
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
            if (num2 == 0) {
                printf("Error: Division by zero is not allowed.\n");
                return 1;
            }
            result = num1 / num2;
            break;
        case '^':
            result = pow(num1, num2);
            break;
        case 'S':
            result = sin(num1);
            break;
        case 'C':
            result = cos(num1);
            break;
        case 'T':
            result = tan(num1);
            break;
        case 'L':
            result = log(num1);
            break;
        case 'E':
            result = exp(num1);
            break;
        case 'P':
            result = PI;
            break;
        default:
            printf("Error: Invalid operator.\n");
            return 1;
    }

    printf("Result: %f\n", result);

    return 0;
}