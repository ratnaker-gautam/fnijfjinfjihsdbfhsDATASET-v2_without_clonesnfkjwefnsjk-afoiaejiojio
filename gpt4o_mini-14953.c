//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: dynamic
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("=== Mortgage Calculator ===\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Exit\n");
    printf("===========================\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;

    return (principal * monthlyInterestRate) / 
           (1 - pow(1 + monthlyInterestRate, -totalPayments));
}

void getUserInputAndCalculate() {
    double principal, annualInterestRate;
    int years;

    printf("Enter the loan principal amount: ");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);

    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    printf("Your monthly payment will be: $%.2lf\n", monthlyPayment);
}

int main() {
    int choice;

    do {
        displayMenu();
        printf("Please select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                getUserInputAndCalculate();
                break;
            case 2:
                printf("Thank you for using the Mortgage Calculator. Goodbye!\n");
                break;
            default:
                printf("Invalid option. Please try again.\n");
        }
    } while (choice != 2);

    return 0;
}