//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("\n---- Mortgage Calculator ----\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Exit\n");
    printf("----------------------------\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;
    double monthlyPayment;

    if (annualInterestRate == 0) {
        monthlyPayment = principal / numberOfPayments; // No interest case
    } else {
        monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    }
    return monthlyPayment;
}

int main() {
    double principal, annualInterestRate, monthlyPayment;
    int years, choice;

    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter the principal amount (loan amount): ");
            scanf("%lf", &principal);
            printf("Enter the annual interest rate (in percentage): ");
            scanf("%lf", &annualInterestRate);
            printf("Enter the term of the loan in years: ");
            scanf("%d", &years);

            monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);

            printf("\n--- Mortgage Payment Details ---\n");
            printf("Loan Amount: $%.2f\n", principal);
            printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
            printf("Term: %d years\n", years);
            printf("Monthly Payment: $%.2f\n", monthlyPayment);
            printf("----------------------------------\n");
        } else if (choice == 2) {
            printf("Thank you for using the Mortgage Calculator. Goodbye!\n");
            break;
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }

    return 0;
}