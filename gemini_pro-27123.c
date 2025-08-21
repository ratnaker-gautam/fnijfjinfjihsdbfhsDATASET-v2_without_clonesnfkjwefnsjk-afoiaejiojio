//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: brave
#include <stdio.h>
#include <math.h>
#include <string.h>

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

// Function to print the calculator menu
void printMenu() {
    printf(ANSI_COLOR_GREEN "Scientific Calculator Menu" ANSI_COLOR_RESET "\n");
    printf("-----------------------------\n");
    printf("1. Addition (+)\n");
    printf("2. Subtraction (-)\n");
    printf("3. Multiplication (*)\n");
    printf("4. Division (/)\n");
    printf("5. Exponentiation (^)\n");
    printf("6. Square Root (sqrt())\n");
    printf("7. Logarithm (log10())\n");
    printf("8. Sine (sin())\n");
    printf("9. Cosine (cos())\n");
    printf("10. Tangent (tan())\n");
    printf("11. Quit\n");
    printf("-----------------------------\n");
    printf("Enter your choice: ");
}

// Function to get the user's choice
int getChoice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}

// Function to perform the addition operation
double add(double num1, double num2) {
    return num1 + num2;
}

// Function to perform the subtraction operation
double subtract(double num1, double num2) {
    return num1 - num2;
}

// Function to perform the multiplication operation
double multiply(double num1, double num2) {
    return num1 * num2;
}

// Function to perform the division operation
double divide(double num1, double num2) {
    return num1 / num2;
}

// Function to perform the exponentiation operation
double exponentiate(double num1, double num2) {
    return pow(num1, num2);
}

// Function to perform the square root operation
double squareRoot(double num) {
    return sqrt(num);
}

// Function to perform the logarithm operation
double logarithm(double num) {
    return log10(num);
}

// Function to perform the sine operation
double sine(double num) {
    return sin(num);
}

// Function to perform the cosine operation
double cosine(double num) {
    return cos(num);
}

// Function to perform the tangent operation
double tangent(double num) {
    return tan(num);
}

// Function to handle the user's choice
void handleChoice(int choice) {
    double num1, num2;
    double result;

    switch (choice) {
        case 1:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = add(num1, num2);
            printf(ANSI_COLOR_YELLOW "Result: %lf" ANSI_COLOR_RESET "\n", result);
            break;
        case 2:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = subtract(num1, num2);
            printf(ANSI_COLOR_YELLOW "Result: %lf" ANSI_COLOR_RESET "\n", result);
            break;
        case 3:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = multiply(num1, num2);
            printf(ANSI_COLOR_YELLOW "Result: %lf" ANSI_COLOR_RESET "\n", result);
            break;
        case 4:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            if (num2 == 0) {
                printf(ANSI_COLOR_RED "Error: Division by zero is undefined." ANSI_COLOR_RESET "\n");
            } else {
                result = divide(num1, num2);
                printf(ANSI_COLOR_YELLOW "Result: %lf" ANSI_COLOR_RESET "\n", result);
            }
            break;
        case 5:
            printf("Enter two numbers: ");
            scanf("%lf %lf", &num1, &num2);
            result = exponentiate(num1, num2);
            printf(ANSI_COLOR_YELLOW "Result: %lf" ANSI_COLOR_RESET "\n", result);
            break;
        case 6:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            if (num1 < 0) {
                printf(ANSI_COLOR_RED "Error: Square root of a negative number is undefined." ANSI_COLOR_RESET "\n");
            } else {
                result = squareRoot(num1);
                printf(ANSI_COLOR_YELLOW "Result: %lf" ANSI_COLOR_RESET "\n", result);
            }
            break;
        case 7:
            printf("Enter a number: ");
            scanf("%lf", &num1);
            if (num1 <= 0) {
                printf(ANSI_COLOR_RED "Error: Logarithm of a non-positive number is undefined." ANSI_COLOR_RESET "\n");
            } else {
                result = logarithm(num1);
                printf(ANSI_COLOR_YELLOW "Result: %lf" ANSI_COLOR_RESET "\n", result);
            }
            break;
        case 8:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            result = sine(num1 * M_PI / 180);
            printf(ANSI_COLOR_YELLOW "Result: %lf" ANSI_COLOR_RESET "\n", result);
            break;
        case 9:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            result = cosine(num1 * M_PI / 180);
            printf(ANSI_COLOR_YELLOW "Result: %lf" ANSI_COLOR_RESET "\n", result);
            break;
        case 10:
            printf("Enter an angle in degrees: ");
            scanf("%lf", &num1);
            result = tangent(num1 * M_PI / 180);
            printf(ANSI_COLOR_YELLOW "Result: %lf" ANSI_COLOR_RESET "\n", result);
            break;
        case 11:
            printf("Goodbye!\n");
            exit(0);
        default:
            printf(ANSI_COLOR_RED "Invalid choice." ANSI_COLOR_RESET "\n");
    }
}

// Main function
int main() {
    int choice;

    do {
        printMenu();
        choice = getChoice();
        handleChoice(choice);
    } while (choice != 11);

    return 0;
}