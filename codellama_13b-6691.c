//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: safe
// Scientific Calculator Implementation
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to perform the requested operation
void perform_operation(char op, float num1, float num2) {
    float result = 0.0;
    switch (op) {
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
        case '^':
            result = pow(num1, num2);
            break;
        case 's':
            result = sin(num1);
            break;
        case 'c':
            result = cos(num1);
            break;
        case 't':
            result = tan(num1);
            break;
        default:
            printf("Invalid operation\n");
            return;
    }
    printf("%.2f\n", result);
}

// Main function
int main() {
    // Get the input
    char op;
    float num1, num2;
    printf("Enter the operation: ");
    scanf("%c", &op);
    printf("Enter the first number: ");
    scanf("%f", &num1);
    printf("Enter the second number: ");
    scanf("%f", &num2);

    // Perform the operation
    perform_operation(op, num1, num2);

    return 0;
}