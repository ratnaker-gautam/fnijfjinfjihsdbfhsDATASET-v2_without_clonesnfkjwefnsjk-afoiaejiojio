//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: rigorous
#include <stdio.h>
#include <math.h>

void clearBuffer() {
    while (getchar() != '\n'); // clear the input buffer
}

void displayMenu() {
    printf("\n--- Mortgage Calculator Menu ---\n");
    printf("1. Calculate Mortgage Payment\n");
    printf("2. Exit\n");
    printf("-------------------------------\n");
    printf("Enter your choice: ");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;
    double monthlyPayment;

    if (annualInterestRate == 0) {
        monthlyPayment = principal / numberOfPayments;
    } else {
        monthlyPayment = (principal * monthlyInterestRate) / 
                         (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    }

    return monthlyPayment;
}

void performCalculation() {
    double principal;
    double annualInterestRate;
    int years;

    printf("Enter the mortgage principal amount: ");
    while (scanf("%lf", &principal) != 1 || principal <= 0) {
        printf("Invalid input. Please enter a positive number: ");
        clearBuffer();
    }

    printf("Enter the annual interest rate (as a percentage): ");
    while (scanf("%lf", &annualInterestRate) != 1 || annualInterestRate < 0) {
        printf("Invalid input. Please enter a non-negative number: ");
        clearBuffer();
    }

    printf("Enter the number of years for the mortgage: ");
    while (scanf("%d", &years) != 1 || years <= 0) {
        printf("Invalid input. Please enter a positive integer: ");
        clearBuffer();
    }

    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    printf("Your monthly payment will be: $%.2lf\n", monthlyPayment);
}

int main() {
    int choice;

    do {
        displayMenu();
        while (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a valid choice: ");
            clearBuffer();
        }

        switch (choice) {
            case 1:
                performCalculation();
                break;
            case 2:
                printf("Exiting the Mortgage Calculator. Thank you!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
                break;
        }
    } while (choice != 2);

    return 0;
}