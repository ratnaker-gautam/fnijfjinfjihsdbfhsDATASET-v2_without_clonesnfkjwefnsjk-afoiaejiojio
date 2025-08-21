//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SIZE 1024

int main() {
    char input[MAX_SIZE];
    double x, y;
    int i, j, k;

    // Read the input string.
    printf("Enter a mathematical expression: ");
    fgets(input, MAX_SIZE, stdin);

    // Tokenize the input string.
    char *tokens[MAX_SIZE];
    i = 0;
    tokens[i++] = strtok(input, " ");
    while ((tokens[i++] = strtok(NULL, " ")) != NULL);

    // Convert the tokens to numbers.
    double numbers[MAX_SIZE];
    for (j = 0; j < i - 1; j++) {
        numbers[j] = atof(tokens[j]);
    }

    // Perform the mathematical operations.
    double result;
    for (k = 0; k < i - 1; k++) {
        switch (tokens[k][0]) {
            case '+':
                result += numbers[k];
                break;
            case '-':
                result -= numbers[k];
                break;
            case '*':
                result *= numbers[k];
                break;
            case '/':
                result /= numbers[k];
                break;
            case '^':
                result = pow(result, numbers[k]);
                break;
            default:
                printf("Invalid operator: %s\n", tokens[k]);
                return EXIT_FAILURE;
        }
    }

    // Print the result.
    printf("Result: %f\n", result);

    return EXIT_SUCCESS;
}