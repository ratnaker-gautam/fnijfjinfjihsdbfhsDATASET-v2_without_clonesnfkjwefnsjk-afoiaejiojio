//MISTRAL-7B DATASET v1.0 Category: User Input Sanitizer ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_SIZE 100

int main() {
    char input[MAX_INPUT_SIZE];
    double num1, num2, result;
    int choice;

    printf("Enter mathematical expression (e.g. 2+3, 4*5, sin(x)): ");
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Remove newline character from fgets input
    size_t len = strlen(input);
    if (len > 0 && input[len - 1] == '\n') {
        input[len - 1] = '\0';
    }

    // Sanitize user input by removing any non-numeric or non-mathematical symbols
    for (int i = 0; i < len; i++) {
        if (!isdigit(input[i]) && input[i] != ' ' && input[i] != '+' && input[i] != '-' && input[i] != '*' && input[i] != '/' && input[i] != '^' && input[i] != '(' && input[i] != ')') {
            for (int j = i; j < len; j++) {
                input[j] = input[j + 1];
            }
            len--;
            i--;
        }
    }

    // Check if user input contains two numbers and an operator
    int hasNum1 = 0, hasNum2 = 0, hasOperator = 0;
    for (int i = 0; i < len; i++) {
        if (isdigit(input[i])) {
            if (!hasNum1) {
                num1 = strtod(&input[i], NULL);
                hasNum1 = 1;
            } else {
                num2 = strtod(&input[i], NULL);
                hasNum2 = 1;
            }
        } else if (input[i] == '+' || input[i] == '-' || input[i] == '*' || input[i] == '/' || input[i] == '^') {
            if (hasNum1 && hasNum2) {
                choice = 0;
                switch (input[i]) {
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
                            printf("Error: Division by zero\n");
                            return 1;
                        }
                        result = num1 / num2;
                        break;
                    case '^':
                        result = pow(num1, num2);
                        break;
                    default:
                        printf("Error: Invalid operator\n");
                        return 1;
                }

                printf("Result: %.2lf\n", result);
                return 0;
            } else {
                hasOperator = 1;
            }
        }
    }

    if (!hasNum1 || !hasNum2 || !hasOperator) {
        printf("Error: Invalid input\n");
        return 1;
    }

    return 0;
}