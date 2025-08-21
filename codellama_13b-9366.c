//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: single-threaded
/* Scientific Calculator Implementation in C
 * Single-threaded style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define constants
#define MAX_INPUT_SIZE 100
#define MAX_OPERATIONS 5

// Define structs
typedef struct {
    char operation;
    float num1;
    float num2;
} Operation;

// Define function prototypes
void menu();
void get_operation(Operation *operation);
float perform_operation(Operation *operation);

int main() {
    // Declare variables
    Operation operation;
    float result;
    char input[MAX_INPUT_SIZE];
    int i;

    // Display menu
    menu();

    // Get user input
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Parse user input
    sscanf(input, "%c %f %f", &operation.operation, &operation.num1, &operation.num2);

    // Perform operation
    result = perform_operation(&operation);

    // Print result
    printf("%.2f\n", result);

    return 0;
}

void menu() {
    printf("Scientific Calculator\n");
    printf("Enter an operation in the format 'operation num1 num2'\n");
    printf("Supported operations: +, -, *, /, ^ (power)\n");
    printf("Example: + 2 3\n");
}

void get_operation(Operation *operation) {
    // Declare variables
    char input[MAX_INPUT_SIZE];

    // Get user input
    fgets(input, MAX_INPUT_SIZE, stdin);

    // Parse user input
    sscanf(input, "%c %f %f", &operation->operation, &operation->num1, &operation->num2);
}

float perform_operation(Operation *operation) {
    // Declare variables
    float result;

    // Perform operation
    switch (operation->operation) {
        case '+':
            result = operation->num1 + operation->num2;
            break;
        case '-':
            result = operation->num1 - operation->num2;
            break;
        case '*':
            result = operation->num1 * operation->num2;
            break;
        case '/':
            result = operation->num1 / operation->num2;
            break;
        case '^':
            result = pow(operation->num1, operation->num2);
            break;
        default:
            result = 0;
            break;
    }

    return result;
}