//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: light-weight
#include <stdio.h>

// Function prototypes
void displayMenu();
int add(int a, int b);
int subtract(int a, int b);
int multiply(int a, int b);
float divide(int a, int b);
void performOperation(int choice);

// Main function
int main() {
    int choice;

    printf("Welcome to the Light-weight C Arithmetic Program!\n");
    printf("Let's do some fun calculations!\n");

    do {
        displayMenu();
        printf("Please enter your choice (1-5, or 0 to exit): ");
        scanf("%d", &choice);

        if (choice != 0) {
            performOperation(choice);
        }

    } while (choice != 0);

    printf("Thank you for using the C Arithmetic Program! Goodbye!\n");
    return 0;
}

// Function to display the menu
void displayMenu() {
    printf("\n--- Arithmetic Operations Menu ---\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Modulo\n");
    printf("0. Exit\n");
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
float divide(int a, int b) {
    if (b == 0) {
        printf("Error: Division by zero!\n");
        return 0.0;
    }
    return (float)a / (float)b;
}

// Function to perform modulo operation
int modulo(int a, int b) {
    if (b == 0) {
        printf("Error: Modulo by zero!\n");
        return 0;
    }
    return a % b;
}

// Function to perform the selected operation
void performOperation(int choice) {
    int a, b;
    printf("Enter the first number: ");
    scanf("%d", &a);
    printf("Enter the second number: ");
    scanf("%d", &b);

    switch (choice) {
        case 1:
            printf("Result of %d + %d = %d\n", a, b, add(a, b));
            break;
        case 2:
            printf("Result of %d - %d = %d\n", a, b, subtract(a, b));
            break;
        case 3:
            printf("Result of %d * %d = %d\n", a, b, multiply(a, b));
            break;
        case 4:
            float result = divide(a, b);
            if (b != 0) {
                printf("Result of %d / %d = %.2f\n", a, b, result);
            }
            break;
        case 5:
            printf("Result of %d %% %d = %d\n", a, b, modulo(a, b));
            break;
        default:
            printf("Invalid choice! Please try again.\n");
    }
    printf("-------------\n");
}