//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SIZE 100

int main() {
    char input[MAX_SIZE];
    double num1, num2, result;
    char operation;

    printf("Welcome to the Ada Lovelace Scientific Calculator!\n");
    while(1) {
        printf("Enter an expression (e.g. 3 + 4 * 5): ");
        fgets(input, MAX_SIZE, stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Split input into numbers and operators
        char *token = strtok(input, " ");
        while(token!= NULL) {
            if(isdigit(token[0])) {
                // Number
                num1 = atof(token);
            } else if(token[0] == '+' || token[0] == '-' || token[0] == '*' || token[0] == '/' || token[0] == '^') {
                // Operator
                operation = token[0];
            }
            token = strtok(NULL, " ");
        }

        switch(operation) {
            case '+':
                num2 = atof(input);
                result = num1 + num2;
                printf("Result: %.2f\n", result);
                break;
            case '-':
                num2 = atof(input);
                result = num1 - num2;
                printf("Result: %.2f\n", result);
                break;
            case '*':
                num2 = atof(input);
                result = num1 * num2;
                printf("Result: %.2f\n", result);
                break;
            case '/':
                num2 = atof(input);
                if(num2 == 0) {
                    printf("Error: Division by zero\n");
                } else {
                    result = num1 / num2;
                    printf("Result: %.2f\n", result);
                }
                break;
            case '^':
                num2 = atof(input);
                result = pow(num1, num2);
                printf("Result: %.2f\n", result);
                break;
            default:
                printf("Invalid operation\n");
        }
    }

    return 0;
}