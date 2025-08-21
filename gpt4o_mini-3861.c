//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SUCCESS 0
#define ERROR_INVALID_INPUT 1
#define ERROR_DIVISION_BY_ZERO 2
#define ERROR_LOG_NEGATIVE 3
#define ERROR_OUT_OF_MEMORY 4

void handleError(int errorCode) {
    switch (errorCode) {
        case SUCCESS:
            printf("Operation completed successfully.\n");
            break;
        case ERROR_INVALID_INPUT:
            printf("Error: Invalid input! Please enter valid numbers.\n");
            break;
        case ERROR_DIVISION_BY_ZERO:
            printf("Error: Division by zero is undefined.\n");
            break;
        case ERROR_LOG_NEGATIVE:
            printf("Error: Logarithm of a negative number is undefined.\n");
            break;
        case ERROR_OUT_OF_MEMORY:
            printf("Error: Memory allocation failed.\n");
            break;
        default:
            printf("Error: Unknown error occurred.\n");
    }
}

double safeDivision(double numerator, double denominator) {
    if (denominator == 0) {
        handleError(ERROR_DIVISION_BY_ZERO);
        return 0; // Returning 0 for safety, but in real case, should handle this properly
    }
    return numerator / denominator;
}

double safeLog(double value) {
    if (value < 0) {
        handleError(ERROR_LOG_NEGATIVE);
        return NAN; // Returning NaN to signify error
    }
    return log(value);
}

int main() {
    char input[256];
    double num1, num2, result;
    
    printf("Welcome to the Mathematical Operations Program!\n");
    printf("You can perform the following operations:\n");
    
    while (1) {
        printf("\nPlease enter two numbers (separated by space) or 'exit' to quit: ");
        fgets(input, sizeof(input), stdin);

        if (strncmp(input, "exit", 4) == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        }

        int scannedItems = sscanf(input, "%lf %lf", &num1, &num2);
        
        if (scannedItems != 2) {
            handleError(ERROR_INVALID_INPUT);
            continue;
        }
        
        printf("You entered: %.2f and %.2f\n", num1, num2);
        
        // Division
        result = safeDivision(num1, num2);
        if (result != 0 || num2 != 0) { // Avoid reporting an error for division by zero
            printf("Division: %.2f / %.2f = %.2f\n", num1, num2, result);
        }
        
        // Logarithm
        result = safeLog(num1);
        if (!isnan(result)) {
            printf("Logarithm: log(%.2f) = %.2f\n", num1, result);
        }

        result = safeLog(num2);
        if (!isnan(result)) {
            printf("Logarithm: log(%.2f) = %.2f\n", num2, result);
        }

        // Calculating powers
        result = pow(num1, num2);
        printf("Power: %.2f ^ %.2f = %.2f\n", num1, num2, result);
    }

    return SUCCESS;
}