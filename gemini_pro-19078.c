//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

int main() {
    // Define the calculator's functions
    double (*functions[])(double) = {
        sin, cos, tan, asin, acos, atan,
        sinh, cosh, tanh, asinh, acosh, atanh,
        exp, log, log10, sqrt, abs, ceil, floor,
        fmod, pow,
    };
    char *function_names[] = {
        "sin", "cos", "tan", "asin", "acos", "atan",
        "sinh", "cosh", "tanh", "asinh", "acosh", "atanh",
        "exp", "log", "log10", "sqrt", "abs", "ceil", "floor",
        "fmod", "pow",
    };

    // Create a stack to store the calculator's operands and operators
    struct stack {
        double *data;
        int size;
        int top;
    } stack;
    stack.size = 100;
    stack.data = malloc(stack.size * sizeof(double));
    stack.top = -1;

    // Create a buffer to store the user's input
    char buffer[1024];

    // Get the user's input
    while (1) {
        printf("> ");
        fgets(buffer, sizeof(buffer), stdin);

        // Parse the user's input
        char *token = strtok(buffer, " ");
        while (token != NULL) {
            // Check if the token is a number
            if (strchr("0123456789.", *token) != NULL) {
                // Push the number onto the stack
                double number = atof(token);
                stack.data[++stack.top] = number;
            }
            // Check if the token is a function
            else {
                // Find the function's index in the functions array
                int index = -1;
                for (int i = 0; i < sizeof(functions) / sizeof(functions[0]); i++) {
                    if (strcmp(token, function_names[i]) == 0) {
                        index = i;
                        break;
                    }
                }

                // Check if the function was found
                if (index == -1) {
                    printf("Error: Invalid function '%s'\n", token);
                }
                // Apply the function to the top operand on the stack
                else {
                    double operand = stack.data[stack.top--];
                    double result = functions[index](operand);
                    stack.data[++stack.top] = result;
                }
            }

            // Get the next token
            token = strtok(NULL, " ");
        }

        // Print the result
        if (stack.top != -1) {
            printf("%f\n", stack.data[stack.top]);
        }
    }

    // Free the stack's data
    free(stack.data);

    return 0;
}