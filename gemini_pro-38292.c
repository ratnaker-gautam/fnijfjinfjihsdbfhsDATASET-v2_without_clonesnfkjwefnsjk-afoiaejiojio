//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to get the user's choice
int getChoice() {
    int choice;
    printf("Enter your choice (1-10): ");
    scanf("%d", &choice);
    return choice;
}

// Function to perform the selected operation
double calculate(int choice, double num1, double num2) {
    switch (choice) {
        case 1:
            return num1 + num2;
        case 2:
            return num1 - num2;
        case 3:
            return num1 * num2;
        case 4:
            return num1 / num2;
        case 5:
            return pow(num1, num2);
        case 6:
            return sqrt(num1);
        case 7:
            return sin(num1);
        case 8:
            return cos(num1);
        case 9:
            return tan(num1);
        case 10:
            exit(0);
        default:
            printf("Invalid choice. Please enter a number between 1 and 10.\n");
            return 0;
    }
}

// Function to print the result
void printResult(double result) {
    printf("The result is: %f\n", result);
}

int main() {
    // Declare variables
    int choice;
    double num1, num2, result;

    // Get the user's choice
    choice = getChoice();

    // Get the operands
    if (choice != 6 && choice != 7 && choice != 8 && choice != 9) {
        printf("Enter the first number: ");
        scanf("%lf", &num1);
        printf("Enter the second number: ");
        scanf("%lf", &num2);
    } else {
        printf("Enter the number: ");
        scanf("%lf", &num1);
    }

    // Perform the calculation
    result = calculate(choice, num1, num2);

    // Print the result
    printResult(result);

    return 0;
}