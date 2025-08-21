//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Define a struct to hold error information
struct Error {
    int code;    // Error code (e.g. 1 for division by zero)
    char message[100]; // Error message
};

// Function to handle errors
void handleError(struct Error *err) {
    if (err->code == 0) {
        printf("Error: %s\n", err->message);
    } else {
        printf("Error %d: %s\n", err->code, err->message);
    }
    exit(EXIT_FAILURE);
}

// Function to perform a calculation and handle errors
double calculate(double a, double b) {
    double result;
    int errCode;

    // Perform calculation
    result = a + b;

    // Check for errors
    if (result == 0) {
        errCode = 1; // Division by zero
    } else if (result == INFINITY) {
        errCode = 2; // Infinity
    } else {
        errCode = 0; // No errors
    }

    // Create an error struct and fill it with information
    struct Error err = {errCode, "Division by zero or infinity"};

    // Call the error handling function
    handleError(&err);

    return result;
}

int main() {
    double a = 5.0;
    double b = 0.0;
    double result = calculate(a, b);

    if (result == INFINITY) {
        printf("Result is infinity\n");
    } else {
        printf("Result is %f\n", result);
    }

    return EXIT_SUCCESS;
}