//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: scalable
#include <stdio.h>
#include <math.h>

#define MAX_EXPR_LEN 1024

// Function to evaluate a postfix expression
double evaluatePostfix(char* expr) {
    // Stack to store operands and operators
    double stack[MAX_EXPR_LEN];
    int top = -1;

    // Iterate over the expression
    for (int i = 0; expr[i] != '\0'; i++) {
        // If the character is an operand, push it onto the stack
        if (expr[i] >= '0' && expr[i] <= '9') {
            stack[++top] = expr[i] - '0';
        }
        // If the character is an operator, pop two operands from the stack, apply the operator, and push the result back onto the stack
        else {
            double op2 = stack[top--];
            double op1 = stack[top--];

            switch (expr[i]) {
            case '+':
                stack[++top] = op1 + op2;
                break;
            case '-':
                stack[++top] = op1 - op2;
                break;
            case '*':
                stack[++top] = op1 * op2;
                break;
            case '/':
                stack[++top] = op1 / op2;
                break;
            case '^':
                stack[++top] = pow(op1, op2);
                break;
            }
        }
    }

    // The top of the stack contains the result of the expression
    return stack[top];
}

int main() {
    // Get the expression from the user
    char expr[MAX_EXPR_LEN];
    printf("Enter a postfix expression: ");
    scanf("%s", expr);

    // Evaluate the expression
    double result = evaluatePostfix(expr);

    // Print the result
    printf("Result: %f\n", result);

    return 0;
}