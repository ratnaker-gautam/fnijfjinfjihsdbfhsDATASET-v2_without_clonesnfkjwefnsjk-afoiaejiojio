//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to print the menu
void print_menu() {
    printf("\nScientific Calculator\n");
    printf("=====================\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Logarithm\n");
    printf("7. Sine\n");
    printf("8. Cosine\n");
    printf("9. Tangent\n");
    printf("10. Quit\n");
    printf("Enter your choice: ");
}

// Function to get the user's choice
int get_choice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}

// Function to get two numbers from the user
void get_numbers(double *num1, double *num2) {
    printf("Enter the first number: ");
    scanf("%lf", num1);
    printf("Enter the second number: ");
    scanf("%lf", num2);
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

// Function to perform the logarithm operation
double logarithm(double num1, double num2) {
    return log(num1) / log(num2);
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

int main() {
    // Print the menu
    print_menu();

    // Get the user's choice
    int choice = get_choice();

    // While the user does not choose to quit
    while (choice != 10) {
        // Get two numbers from the user
        double num1, num2;
        get_numbers(&num1, &num2);

        // Perform the operation based on the user's choice
        double result;
        switch (choice) {
            case 1:
                result = add(num1, num2);
                break;
            case 2:
                result = subtract(num1, num2);
                break;
            case 3:
                result = multiply(num1, num2);
                break;
            case 4:
                result = divide(num1, num2);
                break;
            case 5:
                result = exponentiate(num1, num2);
                break;
            case 6:
                result = logarithm(num1, num2);
                break;
            case 7:
                result = sine(num1);
                break;
            case 8:
                result = cosine(num1);
                break;
            case 9:
                result = tangent(num1);
                break;
            default:
                printf("Invalid choice. Please enter a number between 1 and 10.\n");
                break;
        }

        // Print the result
        printf("Result: %lf\n", result);

        // Print the menu again
        print_menu();

        // Get the user's choice again
        choice = get_choice();
    }

    return 0;
}