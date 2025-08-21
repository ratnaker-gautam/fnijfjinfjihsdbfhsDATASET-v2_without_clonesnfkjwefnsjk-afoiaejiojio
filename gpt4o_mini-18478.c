//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: real-life
#include <stdio.h>
#include <math.h>

void clearInputBuffer() {
    while (getchar() != '\n');
}

void displayMenu() {
    printf("\n--- Mortgage Calculator ---\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Exit\n");
    printf("---------------------------\n");
    printf("Select an option: ");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;
    
    if (annualInterestRate == 0) {
        return principal / totalPayments; // If interest rate is 0, return simple division
    }

    double monthlyPayment = (principal * monthlyInterestRate) / 
                            (1 - pow(1 + monthlyInterestRate, -totalPayments));
    
    return monthlyPayment;
}

void getUserInput(double *principal, double *annualInterestRate, int *years) {
    printf("Enter the loan amount (Principal): ");
    while (scanf("%lf", principal) != 1 || *principal <= 0) {
        printf("Invalid input. Please enter a positive number: ");
        clearInputBuffer();
    }

    printf("Enter the annual interest rate (in %%): ");
    while (scanf("%lf", annualInterestRate) != 1 || *annualInterestRate < 0) {
        printf("Invalid input. Please enter a non-negative number: ");
        clearInputBuffer();
    }

    printf("Enter the loan term (in years): ");
    while (scanf("%d", years) != 1 || *years <= 0) {
        printf("Invalid input. Please enter a positive integer: ");
        clearInputBuffer();
    }
}

int main() {
    int option;
    double principal, annualInterestRate;
    int years;

    do {
        displayMenu();
        while (scanf("%d", &option) != 1) {
            printf("Invalid input. Please select a valid option (1 or 2): ");
            clearInputBuffer();
        }
        clearInputBuffer(); // clear remaining newline

        if (option == 1) {
            getUserInput(&principal, &annualInterestRate, &years);
            double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
            printf("\nYour monthly payment is: %.2lf\n", monthlyPayment);
        } else if (option == 2) {
            printf("Exiting the program. Thank you!\n");
        } else {
            printf("Invalid option. Please try again.\n");
        }

    } while (option != 2);

    return 0;
}