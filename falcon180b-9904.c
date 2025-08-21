//Falcon-180B DATASET v1.0 Category: Scientific Calculator Implementation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <math.h>

#define MAX_INPUT_SIZE 100
#define MAX_OUTPUT_SIZE 100

// Function prototypes
void input_function(char *input_buffer);
void calculate_function(double *operand1, double *operand2, char operation);
void output_function(double result);

int main() {
    char input_buffer[MAX_INPUT_SIZE];
    double operand1, operand2;
    char operation;

    printf("Welcome to the Scientific Calculator!\n");

    // Main loop
    while (1) {
        printf("Enter an expression: ");
        input_function(input_buffer);

        // Convert input string to lowercase
        for (int i = 0; i < strlen(input_buffer); i++) {
            input_buffer[i] = tolower(input_buffer[i]);
        }

        // Parse input string
        operand1 = atof(strtok(input_buffer, " "));
        operation = input_buffer[strcspn(input_buffer, "+-*/^()")];
        operand2 = atof(strtok(NULL, " "));

        // Perform calculation
        calculate_function(&operand1, &operand2, operation);

        // Display result
        output_function(operand1);
        printf("\n");
    }

    return 0;
}

// Function to handle user input
void input_function(char *input_buffer) {
    fgets(input_buffer, MAX_INPUT_SIZE, stdin);
    input_buffer[strcspn(input_buffer, "\n")] = '\0';
}

// Function to perform calculation
void calculate_function(double *operand1, double *operand2, char operation) {
    switch (operation) {
        case '+':
            *operand1 += *operand2;
            break;
        case '-':
            *operand1 -= *operand2;
            break;
        case '*':
            *operand1 *= *operand2;
            break;
        case '/':
            if (*operand2 == 0) {
                printf("Error: Division by zero\n");
                exit(1);
            }
            *operand1 /= *operand2;
            break;
        case '^':
            *operand1 = pow(*operand1, *operand2);
            break;
        case '(':
            break;
        case ')':
            break;
        default:
            printf("Error: Invalid operation\n");
            exit(1);
    }
}

// Function to display result
void output_function(double result) {
    printf("Result: %.2f\n", result);
}