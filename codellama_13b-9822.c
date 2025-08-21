//Code Llama-13B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: paranoid
/*
 * Scientific Calculator Implementation in a Paranoid Style
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define MAX_STR_LEN 1024

// Function declarations
void prompt(char*);
void calculate(char*, double*);

int main() {
    char input[MAX_STR_LEN];
    double result;

    while (1) {
        prompt(input);
        calculate(input, &result);
        printf("Result: %f\n", result);
    }

    return 0;
}

void prompt(char* input) {
    printf("Enter an expression: ");
    fgets(input, MAX_STR_LEN, stdin);
}

void calculate(char* input, double* result) {
    // Check for parentheses
    if (input[0] == '(' && input[strlen(input) - 1] == ')') {
        // Remove parentheses
        input[0] = ' ';
        input[strlen(input) - 1] = ' ';
    }

    // Check for unary operators
    if (input[0] == '-' || input[0] == '+') {
        // Remove unary operator
        input[0] = ' ';
    }

    // Check for binary operators
    if (input[1] == '+' || input[1] == '-' || input[1] == '*' || input[1] == '/') {
        // Remove binary operator
        input[1] = ' ';
    }

    // Convert input to double
    *result = atof(input);
}