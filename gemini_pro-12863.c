//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Elementary, my dear Watson!
int main() {
    // Declare variables like the fog in London streets
    double num1, num2, result;
    char choice;

    // Greet the user with a deductive salutation
    printf("Welcome to Sherlock's Scientific Calculator, my dear Watson.\n");

    // Loop until the mystery is solved (or the user exits)
    while (1) {
        // Present the user with a list of investigative options
        printf("\nElementary choices, my dear Watson:\n");
        printf("1. Addition\n");
        printf("2. Subtraction\n");
        printf("3. Multiplication\n");
        printf("4. Division\n");
        printf("5. Exponentiation\n");
        printf("6. Square Root\n");
        printf("7. Logarithm (base 10)\n");
        printf("8. Trigonometry (sin, cos, tan)\n");
        printf("9. Exit the investigation\n");

        // Allow the user to input their choice
        printf("\nYour choice, my dear Watson: ");
        scanf(" %c", &choice);

        // Handle the user's choice like a master detective
        switch (choice) {
            case '1':
                // Addition: Solve the mystery of two numbers coming together
                printf("\nEnter the first number, my dear Watson: ");
                scanf(" %lf", &num1);
                printf("Enter the second number, my dear Watson: ");
                scanf(" %lf", &num2);
                result = num1 + num2;
                printf("\nThe sum, my dear Watson: %.2lf\n", result);
                break;
            case '2':
                // Subtraction: Unravel the enigma of one number departing from another
                printf("\nEnter the minuend, my dear Watson: ");
                scanf(" %lf", &num1);
                printf("Enter the subtrahend, my dear Watson: ");
                scanf(" %lf", &num2);
                result = num1 - num2;
                printf("\nThe difference, my dear Watson: %.2lf\n", result);
                break;
            case '3':
                // Multiplication: Multiply clues to reach the truth
                printf("\nEnter the first factor, my dear Watson: ");
                scanf(" %lf", &num1);
                printf("Enter the second factor, my dear Watson: ");
                scanf(" %lf", &num2);
                result = num1 * num2;
                printf("\nThe product, my dear Watson: %.2lf\n", result);
                break;
            case '4':
                // Division: Separate the wheat from the chaff
                printf("\nEnter the dividend, my dear Watson: ");
                scanf(" %lf", &num1);
                printf("Enter the divisor, my dear Watson: ");
                scanf(" %lf", &num2);
                // Check for division by zero, like a detective checks for alibis
                if (num2 == 0) {
                    printf("\nElementary, my dear Watson: Division by zero is a mathematical impossibility.\n");
                } else {
                    result = num1 / num2;
                    printf("\nThe quotient, my dear Watson: %.2lf\n", result);
                }
                break;
            case '5':
                // Exponentiation: Raise the stakes to new heights
                printf("\nEnter the base, my dear Watson: ");
                scanf(" %lf", &num1);
                printf("Enter the exponent, my dear Watson: ");
                scanf(" %lf", &num2);
                result = pow(num1, num2);
                printf("\nThe result, my dear Watson: %.2lf\n", result);
                break;
            case '6':
                // Square Root: Uncover hidden depths
                printf("\nEnter the number, my dear Watson: ");
                scanf(" %lf", &num1);
                // Check for negative numbers, like a detective checks for inconsistencies
                if (num1 < 0) {
                    printf("\nElementary, my dear Watson: Square roots of negative numbers are beyond the realm of real numbers.\n");
                } else {
                    result = sqrt(num1);
                    printf("\nThe square root, my dear Watson: %.2lf\n", result);
                }
                break;
            case '7':
                // Logarithm: Decipher the secrets hidden within numbers
                printf("\nEnter the number, my dear Watson: ");
                scanf(" %lf", &num1);
                // Check for non-positive numbers, like a detective checks for suspects
                if (num1 <= 0) {
                    printf("\nElementary, my dear Watson: Logarithms of non-positive numbers are undefined.\n");
                } else {
                    result = log10(num1);
                    printf("\nThe logarithm (base 10), my dear Watson: %.2lf\n", result);
                }
                break;
            case '8':
                // Trigonometry: Unravel the mysteries of angles
                printf("\nEnter the angle (in degrees), my dear Watson: ");
                scanf(" %lf", &num1);
                // Convert to radians, like a detective converts clues to evidence
                num1 = num1 * M_PI / 180;
                printf("\nElementary, my dear Watson: The results in radians:\n");
                printf("Sine: %.2lf\n", sin(num1));
                printf("Cosine: %.2lf\n", cos(num1));
                printf("Tangent: %.2lf\n", tan(num1));
                break;
            // Exit the investigation, like a detective closing a case
            case '9':
                printf("\nThank you for your assistance, my dear Watson. The investigation is now closed.\n");
                exit(0);
            // Handle invalid choices, like a detective handles red herrings
            default:
                printf("\nElementary, my dear Watson: Invalid choice. Please try again.\n");
        }
    }

    return 0;
}