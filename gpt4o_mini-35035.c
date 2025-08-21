//GPT-4o-mini DATASET v1.0 Category: Scientific Calculator Implementation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

void displayMenu();
int getChoice();
void performCalculation(int choice);
void addition();
void subtraction();
void multiplication();
void division();
void exponentiation();
void squareRoot();
void logarithm();
void paranoidMode();

int main() {
    while (true) {
        // Call the paranoid mode to always stay vigilant
        paranoidMode();
        
        // Display the menu and get user's choice
        displayMenu();
        int choice = getChoice();

        // Check if the user wants to exit
        if (choice == 0) {
            printf("Exiting calculator. Are you sure? (yes: 1 / no: 0): ");
            int confirm;
            scanf("%d", &confirm);
            if (confirm == 1) break; // Confirm exit
            
            // If the answer isn't "yes", continue to next iteration
            printf("Continuing session... Vigilance is essential!\n");
            continue;
        }

        // Perform the calculation based on the user's choice
        performCalculation(choice);
    }
    return 0;
}

void displayMenu() {
    printf("\n*** Paranoid Scientific Calculator ***\n");
    printf("0. Exit\n");
    printf("1. Addition\n");
    printf("2. Subtraction\n");
    printf("3. Multiplication\n");
    printf("4. Division\n");
    printf("5. Exponentiation\n");
    printf("6. Square Root\n");
    printf("7. Logarithm\n");
    printf("Choose an option: ");
}

int getChoice() {
    int choice;
    if (scanf("%d", &choice) != 1) {
        printf("Unexpected input! Try again.\n");
        scanf("%*s"); // Clear the invalid input
        return getChoice(); // Recursion to re-ask choice
    }

    // Input validation
    if (choice < 0 || choice > 7) {
        printf("Out of bounds! Valid options are between 0 and 7. Retrying...\n");
        return getChoice();
    }
    return choice;
}

void performCalculation(int choice) {
    switch (choice) {
        case 1: addition(); break;
        case 2: subtraction(); break;
        case 3: multiplication(); break;
        case 4: division(); break;
        case 5: exponentiation(); break;
        case 6: squareRoot(); break;
        case 7: logarithm(); break;
        default: printf("This should never happen! Exiting conscience...\n");
    }
}

void addition() {
    double a, b;
    printf("Enter two numbers for addition: ");
    scanf("%lf %lf", &a, &b);
    printf("Result = %lf\n", a + b);
}

void subtraction() {
    double a, b;
    printf("Enter two numbers for subtraction: ");
    scanf("%lf %lf", &a, &b);
    printf("Result = %lf\n", a - b);
}

void multiplication() {
    double a, b;
    printf("Enter two numbers for multiplication: ");
    scanf("%lf %lf", &a, &b);
    printf("Result = %lf\n", a * b);
}

void division() {
    double a, b;
    printf("Enter two numbers for division: ");
    scanf("%lf %lf", &a, &b);
    if (b == 0) {
        printf("Division by zero is suspicious! Calculation aborted.\n");
    } else {
        printf("Result = %lf\n", a / b);
    }
}

void exponentiation() {
    double base, exponent;
    printf("Enter base and exponent: ");
    scanf("%lf %lf", &base, &exponent);
    printf("Result = %lf\n", pow(base, exponent));
}

void squareRoot() {
    double num;
    printf("Enter a number for square root: ");
    scanf("%lf", &num);
    if (num < 0) {
        printf("Negative numbers are a trap! Can't compute square root.\n");
    } else {
        printf("Result = %lf\n", sqrt(num));
    }
}

void logarithm() {
    double num;
    printf("Enter a number for logarithm: ");
    scanf("%lf", &num);
    if (num <= 0) {
        printf("Logarithm of non-positive numbers is dangerous! Try a different value.\n");
    } else {
        printf("Result = %lf\n", log(num));
    }
}

void paranoidMode() {
    // Eerie alert of paranoia slicing through reasoning
    printf("\n--- Be vigilant! Calculating can be treacherous! ---\n");
}