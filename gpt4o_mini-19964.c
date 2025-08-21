//GPT-4o-mini DATASET v1.0 Category: Metadata Extractor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_OPERATORS 10
#define MAX_OPERANDS 100

// Function declarations
void analyzeExpression(const char* expression, int* operatorCount, int* operandCount, int* operatorTypes);
void printStatistics(int operatorCount, int operandCount, int* operatorTypes);

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    int totalOperators = 0, totalOperands = 0;
    int operatorTypes[MAX_OPERATORS] = {0};

    // Opening the file for reading
    file = fopen("math_expressions.txt", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file math_expressions.txt\n");
        return EXIT_FAILURE;
    }

    // Reading each line from the file
    while (fgets(line, sizeof(line), file)) {
        int operatorCount = 0;
        int operandCount = 0;
        int operatorTypesLocal[MAX_OPERATORS] = {0};

        // Analyze the mathematical expression
        analyzeExpression(line, &operatorCount, &operandCount, operatorTypesLocal);

        // Aggregate statistics
        totalOperators += operatorCount;
        totalOperands += operandCount;

        for (int i = 0; i < MAX_OPERATORS; i++) {
            if (operatorTypesLocal[i] > 0) {
                operatorTypes[i] += operatorTypesLocal[i];
            }
        }
    }

    // Close the file
    fclose(file);

    // Print the overall statistics
    printStatistics(totalOperators, totalOperands, operatorTypes);
    return EXIT_SUCCESS;
}

void analyzeExpression(const char* expression, int* operatorCount, int* operandCount, int* operatorTypes) {
    const char *operators = "+-*/^";
    char *token;
    char *exprCopy = strdup(expression); // Duplicate to tokenize
    char *delimiter = " \n";  // Tokens separated by space and newline

    // Tokenize the expression
    token = strtok(exprCopy, delimiter);
    while (token != NULL) {
        if (strchr(operators, token[0]) != NULL && strlen(token) == 1) {
            // Count as operator
            (*operatorCount)++;
            operatorTypes[strchr(operators, token[0]) - operators]++;
        } else {
            // Count as operand
            int isOperand = 1;
            for (size_t i = 0; i < strlen(token); i++) {
                if (!isdigit(token[i]) && token[i] != '.') {
                    isOperand = 0;
                    break;
                }
            }
            if (isOperand) {
                (*operandCount)++;
            }
        }
        token = strtok(NULL, delimiter);
    }
    free(exprCopy);
}

void printStatistics(int operatorCount, int operandCount, int* operatorTypes) {
    const char *operators = "+-*/^";
    printf("Total Operators Count: %d\n", operatorCount);
    printf("Total Operands Count: %d\n", operandCount);
    printf("Operator Counts:\n");

    for (int i = 0; i < strlen(operators); i++) {
        printf(" Operator '%c': %d\n", operators[i], operatorTypes[i]);
    }

    printf("Overall Ratios: %.2f (Operators) : %.2f (Operands)\n", 
            (double)operatorCount / (operatorCount + operandCount),
            (double)operandCount / (operatorCount + operandCount));
}