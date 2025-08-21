//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_OPERATIONS 50

typedef enum { ADDITION, SUBTRACTION, MULTIPLICATION, DIVISION } Operation;

typedef struct {
    int operand1;
    int operand2;
    Operation operation;
} Expression;

void generateRandomExpressions(Expression* expressions, int size) {
    for (int i = 0; i < size; i++) {
        expressions[i].operand1 = rand() % 100 + 1; // Random number between 1 and 100
        expressions[i].operand2 = rand() % 100 + 1; // Random number between 1 and 100
        expressions[i].operation = rand() % 4; // Randomly select an operation
    }
}

void performOperation(Expression expr, float* result) {
    switch (expr.operation) {
        case ADDITION:
            *result = expr.operand1 + expr.operand2;
            break;
        case SUBTRACTION:
            *result = expr.operand1 - expr.operand2;
            break;
        case MULTIPLICATION:
            *result = expr.operand1 * expr.operand2;
            break;
        case DIVISION:
            *result = expr.operand2 != 0 ? (float)expr.operand1 / expr.operand2 : 0; // Prevent division by zero
            break;
    }
}

void printOperations(Expression* expressions, int size) {
    for (int i = 0; i < size; i++) {
        printf("Expression %d: ", i + 1);
        switch (expressions[i].operation) {
            case ADDITION:
                printf("%d + %d\n", expressions[i].operand1, expressions[i].operand2);
                break;
            case SUBTRACTION:
                printf("%d - %d\n", expressions[i].operand1, expressions[i].operand2);
                break;
            case MULTIPLICATION:
                printf("%d * %d\n", expressions[i].operand1, expressions[i].operand2);
                break;
            case DIVISION:
                printf("%d / %d\n", expressions[i].operand1, expressions[i].operand2);
                break;
        }
    }
}

void printResults(Expression* expressions, float* results, int size) {
    printf("\nResults:\n");
    for (int i = 0; i < size; i++) {
        printf("Result of expression %d: %.2f\n", i + 1, results[i]);
    }
}

void saveResultsToFile(Expression* expressions, float* results, int size, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file!\n");
        return;
    }
    
    for (int i = 0; i < size; i++) {
        fprintf(file, "Expression %d: ", i + 1);
        switch (expressions[i].operation) {
            case ADDITION:
                fprintf(file, "%d + %d = %.2f\n", expressions[i].operand1, expressions[i].operand2, results[i]);
                break;
            case SUBTRACTION:
                fprintf(file, "%d - %d = %.2f\n", expressions[i].operand1, expressions[i].operand2, results[i]);
                break;
            case MULTIPLICATION:
                fprintf(file, "%d * %d = %.2f\n", expressions[i].operand1, expressions[i].operand2, results[i]);
                break;
            case DIVISION:
                fprintf(file, "%d / %d = %.2f\n", expressions[i].operand1, expressions[i].operand2, results[i]);
                break;
        }
    }
    
    fclose(file);
    printf("Results saved to %s\n", filename);
}

int main() {
    srand(time(NULL));
    Expression expressions[MAX_OPERATIONS];
    float results[MAX_OPERATIONS];
    
    // Generate random expressions
    generateRandomExpressions(expressions, MAX_OPERATIONS);
    
    // Print generated operations
    printOperations(expressions, MAX_OPERATIONS);
    
    // Perform calculations and store results
    for (int i = 0; i < MAX_OPERATIONS; i++) {
        performOperation(expressions[i], &results[i]);
    }
    
    // Print results of calculations
    printResults(expressions, results, MAX_OPERATIONS);
    
    // Save results to a file
    saveResultsToFile(expressions, results, MAX_OPERATIONS, "results.txt");
    
    return 0;
}