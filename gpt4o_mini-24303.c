//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_INPUT 100
#define OPERATIONS_COUNT 5

// Function prototypes
void display_operations();
double perform_operation(int operation, double num1, double num2);
void visualize_result(double result);

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Artificial Intelligence greeting
    printf("Greetings, Earthling! I am the Arithmetic AI of the Future™.\n");
    printf("I can perform various arithmetic operations in a blink!\n\n");

    while (1) {
        double num1, num2;
        int operation;

        // Display available operations
        display_operations();

        // Get user input for operation
        printf("Choose an operation (0-%d) or -1 to exit: ", OPERATIONS_COUNT - 1);
        scanf("%d", &operation);

        if (operation == -1) {
            break; // Exit the loop
        } else if (operation < 0 || operation >= OPERATIONS_COUNT) {
            printf("Invalid operation! Please try again.\n\n");
            continue; // Retry
        }

        // Get user input numbers
        printf("Enter the first number (0 - %d): ", MAX_INPUT);
        scanf("%lf", &num1);
        printf("Enter the second number (0 - %d): ", MAX_INPUT);
        scanf("%lf", &num2);

        // Perform the selected operation
        double result = perform_operation(operation, num1, num2);

        // Visualize the result
        visualize_result(result);

        printf("\nWould you like to perform another operation? (1 for Yes, Any other key for No): ");
        int continue_operation;
        scanf("%d", &continue_operation);
        if (continue_operation != 1) {
            break; // Exit the loop
        }
        printf("\n");
    }

    printf("Operation complete. Until next time, Earthling! 👽\n");
    return 0;
}

// Function to display available operations
void display_operations() {
    printf("Available Operations:\n");
    printf("0: Addition\n");
    printf("1: Subtraction\n");
    printf("2: Multiplication\n");
    printf("3: Division\n");
    printf("4: Power (num1 ^ num2)\n");
}

// Function to perform the specified arithmetic operation
double perform_operation(int operation, double num1, double num2) {
    switch (operation) {
        case 0:
            return num1 + num2; // Addition
        case 1:
            return num1 - num2; // Subtraction
        case 2:
            return num1 * num2; // Multiplication
        case 3:
            if (num2 == 0) {
                printf("Error: Division by zero is undefined.\n");
                return 0; // Return an error code
            }
            return num1 / num2; // Division
        case 4:
            return pow(num1, num2); // Power
        default:
            return 0; // Default case, should never happen
    }
}

// Function to visualize the result creatively
void visualize_result(double result) {
    printf("\n🌌 Visualizing the result...\n");
    printf("Result: %.2f\n", result);
    
    // Graphical representation using stars
    int stars = (int)fabs(result); // Get absolute value for graphical output
    if (stars > 50) stars = 50; // Limit number of stars for visualization maximum
    printf("Result Visualization: ");
    for (int i = 0; i < stars; i++) {
        printf("★");
    }
    printf("\n");
}