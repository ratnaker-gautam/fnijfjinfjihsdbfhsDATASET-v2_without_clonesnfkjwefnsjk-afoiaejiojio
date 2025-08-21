//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_OPERATIONS 10

typedef struct {
    char operator;
    double operand1;
    double operand2;
    double result;
} MathOperation;

// Function prototypes
void generateOperations(MathOperation* operations, int count);
void performOperations(MathOperation* operations, int count);
void displayOperations(MathOperation* operations, int count);
void freeOperations(MathOperation* operations);

int main() {
    srand(time(NULL));
    
    MathOperation* operations = malloc(MAX_OPERATIONS * sizeof(MathOperation));
    if (operations == NULL) {
        fprintf(stderr, "Error allocating memory.\n");
        return 1;
    }

    // Generate random operations
    generateOperations(operations, MAX_OPERATIONS);
    
    // Perform operations
    performOperations(operations, MAX_OPERATIONS);
    
    // Display operations and their results
    displayOperations(operations, MAX_OPERATIONS);
    
    // Free allocated memory
    freeOperations(operations);
    
    return 0;
}

// Function to generate random math operations
void generateOperations(MathOperation* operations, int count) {
    char operators[] = {'+', '-', '*', '/'};
    
    for (int i = 0; i < count; i++) {
        operations[i].operator = operators[rand() % 4];
        operations[i].operand1 = rand() % 100 + 1; // Random operand between 1 to 100
        operations[i].operand2 = rand() % 100 + 1; // Random operand between 1 to 100
    }
}

// Function to perform the generated math operations
void performOperations(MathOperation* operations, int count) {
    for (int i = 0; i < count; i++) {
        switch (operations[i].operator) {
            case '+':
                operations[i].result = operations[i].operand1 + operations[i].operand2;
                break;
            case '-':
                operations[i].result = operations[i].operand1 - operations[i].operand2;
                break;
            case '*':
                operations[i].result = operations[i].operand1 * operations[i].operand2;
                break;
            case '/':
                operations[i].result = operations[i].operand2 != 0 ? operations[i].operand1 / operations[i].operand2 : 0;
                break;
            default:
                fprintf(stderr, "Unknown operator: %c\n", operations[i].operator);
        }
    }
}

// Function to display the operations and their results
void displayOperations(MathOperation* operations, int count) {
    printf("Math Operations and Results:\n");
    printf("------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%.2f %c %.2f = %.2f\n", 
               operations[i].operand1, 
               operations[i].operator, 
               operations[i].operand2, 
               operations[i].result);
    }
    printf("------------------------------\n");
}

// Function to free allocated memory (if any)
void freeOperations(MathOperation* operations) {
    free(operations);
}