//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

// Function to display a beautiful greeting message
void displayGreeting() {
    printf("Welcome to the Tranquil Arithmetic Program!\n");
    printf("In this peaceful haven, we shall explore the wonders of basic arithmetic.\n");
    printf("Let's embark on this calm journey together...\n\n");
}

// Function to perform addition
int add(int a, int b) {
    return a + b;
}

// Function to perform subtraction
int subtract(int a, int b) {
    return a - b;
}

// Function to perform multiplication
int multiply(int a, int b) {
    return a * b;
}

// Function to perform division
float divide(float a, float b) {
    if (b == 0) {
        printf("Division by zero is not allowed. Let's just admire the beauty of numbers instead!\n");
        return 0.0; // Return zero if division by zero occurs
    }
    return a / b;
}

// Function to perform modulus
int modulus(int a, int b) {
    return a % b;
}

// Function to display a menu of operations
void displayMenu() {
    printf("Choose an arithmetic operation to perform:\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Modulus\n");
    printf("6. Exit\n");
}

// Function to get user input for two numbers
void getInput(int *a, int *b) {
    printf("Please enter the first number: ");
    scanf("%d", a);
    printf("Please enter the second number: ");
    scanf("%d", b);
}

// Main function
int main() {
    int choice, num1, num2;
    float result;

    // Displaying the greeting message and introducing the program
    displayGreeting();

    // Initiating a peaceful loop until the user decides to exit
    do {
        displayMenu();
        printf("Please select an option (1-6): ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
                getInput(&num1, &num2);
                result = add(num1, num2);
                printf("The result of %d + %d is: %.2f\n", num1, num2, result);
                break;

            case 2: 
                getInput(&num1, &num2);
                result = subtract(num1, num2);
                printf("The result of %d - %d is: %.2f\n", num1, num2, result);
                break;

            case 3: 
                getInput(&num1, &num2);
                result = multiply(num1, num2);
                printf("The result of %d * %d is: %.2f\n", num1, num2, result);
                break;

            case 4: 
                int a, b;
                printf("Please enter the first number (floating-point): ");
                scanf("%d", &a);
                printf("Please enter the second number (floating-point): ");
                scanf("%d", &b);
                result = divide((float)a, (float)b);
                if (b != 0) {
                    printf("The result of %.2f / %.2f is: %.2f\n", (float)a, (float)b, result);
                }
                break;

            case 5: 
                getInput(&num1, &num2);
                result = modulus(num1, num2);
                printf("The result of %d %% %d is: %d\n", num1, num2, (int)result);
                break;

            case 6: 
                printf("Thank you for visiting our peaceful arithmetic haven!\n");
                printf("Wishing you tranquility and joy in all your calculations!\n");
                break;

            default: 
                printf("That was not a valid option. Please choose again.\n");
                break;
        }

        // Adding a line break for aesthetics
        printf("\n");

    } while (choice != 6);

    return 0;
}