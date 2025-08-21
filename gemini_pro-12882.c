//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Function to check if a string is a number
int is_number(const char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] < '0' || str[i] > '9') {
            return 0;
        }
    }
    return 1;
}

// Function to get the value of a number
double get_number(const char *str) {
    double num = 0;
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        num *= 10;
        num += str[i] - '0';
    }
    return num;
}

// Function to perform a calculation
double calculate(const char *op, double num1, double num2) {
    double result = 0;
    if (strcmp(op, "+") == 0) {
        result = num1 + num2;
    } else if (strcmp(op, "-") == 0) {
        result = num1 - num2;
    } else if (strcmp(op, "*") == 0) {
        result = num1 * num2;
    } else if (strcmp(op, "/") == 0) {
        result = num1 / num2;
    } else if (strcmp(op, "^") == 0) {
        result = pow(num1, num2);
    } else if (strcmp(op, "sqrt") == 0) {
        result = sqrt(num1);
    } else if (strcmp(op, "sin") == 0) {
        result = sin(num1);
    } else if (strcmp(op, "cos") == 0) {
        result = cos(num1);
    } else if (strcmp(op, "tan") == 0) {
        result = tan(num1);
    }
    return result;
}

// Main function
int main() {
    // Get the input string
    char input[100];
    printf("Enter a calculation: ");
    fgets(input, sizeof(input), stdin);

    // Tokenize the input string
    char *tokens[10];
    int num_tokens = 0;
    char *token = strtok(input, " ");
    while (token != NULL) {
        tokens[num_tokens++] = token;
        token = strtok(NULL, " ");
    }

    // Check if the input is valid
    if (num_tokens < 3 || num_tokens > 4) {
        printf("Invalid input\n");
        return 1;
    }

    // Get the operator
    char *op = tokens[1];

    // Get the numbers
    double num1 = get_number(tokens[0]);
    double num2 = 0;
    if (num_tokens == 4) {
        num2 = get_number(tokens[3]);
    }

    // Perform the calculation
    double result = calculate(op, num1, num2);

    // Print the result
    printf("Result: %f\n", result);

    return 0;
}