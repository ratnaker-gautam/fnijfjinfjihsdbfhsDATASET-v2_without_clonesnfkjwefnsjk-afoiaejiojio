//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_INPUT_LENGTH 100

int main() {
    char input[MAX_INPUT_LENGTH];
    double num1, num2, result;
    char operation;

    // Post-apocalyptic greeting
    printf("Welcome to the wasteland's scientific calculator\n");

    while (1) {
        printf("Enter your calculation (up to %d characters): ", MAX_INPUT_LENGTH - 1);
        fgets(input, MAX_INPUT_LENGTH, stdin);

        // Remove newline character at the end of input
        input[strcspn(input, "\n")] = '\0';

        // Check if input is a valid calculation
        if (sscanf(input, "%lf %c %lf", &num1, &operation, &num2)!= 3) {
            printf("Invalid input\n");
            continue;
        }

        // Perform calculation based on the given operation
        switch (operation) {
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
                    printf("Division by zero is not allowed in the wasteland\n");
                    continue;
                }
                result = num1 / num2;
                break;
            case '^':
                result = pow(num1, num2);
                break;
            default:
                printf("Invalid operation\n");
                continue;
        }

        // Post-apocalyptic result
        printf("Result: %.2lf\n", result);
    }

    return 0;
}