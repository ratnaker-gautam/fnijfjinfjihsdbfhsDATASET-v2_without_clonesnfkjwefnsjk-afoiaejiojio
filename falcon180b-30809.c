//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

#define MAX_LEN 100

int main() {
    char input[MAX_LEN];
    int i = 0;
    double num1, num2, result;
    char operator;

    printf("Enter an expression (up to %d characters): ", MAX_LEN - 1);
    fgets(input, MAX_LEN, stdin);

    for (i = 0; input[i]!= '\0'; i++) {
        if (isdigit(input[i]) || input[i] == '.') {
            continue;
        } else if (input[i] == '+' || input[i] == '-' || input[i] == '*' || input[i] == '/' || input[i] == '^') {
            operator = input[i];
        } else {
            printf("Invalid input\n");
            return 1;
        }
    }

    if (operator == '\0') {
        printf("Invalid input\n");
        return 1;
    }

    num1 = strtod(input, NULL);
    num2 = strtod(input + i + 1, NULL);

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
                printf("Division by zero\n");
                return 1;
            }
            result = num1 / num2;
            break;
        case '^':
            if (num2 == 0) {
                printf("Invalid input\n");
                return 1;
            }
            result = pow(num1, num2);
            break;
        default:
            printf("Invalid input\n");
            return 1;
    }

    printf("%.2f %c %.2f = %.2f\n", num1, operator, num2, result);

    return 0;
}