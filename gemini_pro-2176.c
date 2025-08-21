//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: sophisticated
#include <stdio.h>
#include <math.h>
#include <assert.h>

// Define supported operators
#define ADDITION '+'
#define SUBTRACTION '-'
#define MULTIPLICATION '*'
#define DIVISION '/'
#define EXPONENTIATION '^'

// Function prototypes
double calculate(double, double, char);
char get_operator();
double get_number();
void print_result(double);

int main() {
    // Welcome message
    printf("Welcome to the advanced scientific calculator!\n\n");

    // Loop to take user input and perform calculations
    while (1) {
        // Get the operand 1
        double operand1 = get_number();

        // Get the operator
        char operator = get_operator();

        // Get the operand 2
        double operand2 = get_number();

        // Perform the calculation
        double result = calculate(operand1, operand2, operator);

        // Print the result
        print_result(result);

        // Ask the user if they want to quit
        printf("Do you want to continue? (y/n): ");
        char choice;
        scanf(" %c", &choice);
        if (choice == 'n') {
            break;
        }
    }

    // Exit message
    printf("Goodbye! Thank you for using the calculator.\n");

    return 0;
}

double get_number() {
    double number;
    printf("Enter a number: ");
    scanf("%lf", &number);
    return number;
}

char get_operator() {
    char operator;
    printf("Enter an operator (+, -, *, /, ^): ");
    scanf(" %c", &operator);
    return operator;
}

double calculate(double operand1, double operand2, char operator) {
    double result;
    switch (operator) {
        case ADDITION:
            result = operand1 + operand2;
            break;
        case SUBTRACTION:
            result = operand1 - operand2;
            break;
        case MULTIPLICATION:
            result = operand1 * operand2;
            break;
        case DIVISION:
            assert(operand2 != 0);  // Check for division by zero error
            result = operand1 / operand2;
            break;
        case EXPONENTIATION:
            result = pow(operand1, operand2);
            break;
        default:
            printf("Invalid operator!\n");
            result = 0;  // Return a default value to prevent undefined behavior
    }
    return result;
}

void print_result(double result) {
    printf("Result: %.2f\n\n", result);
}