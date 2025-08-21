//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: all-encompassing
#include <stdio.h>
#include <math.h>

void displayMenu() {
    printf("\n--- Mortgage Calculator ---\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Exit\n");
    printf("--------------------------\n");
    printf("Please choose an option: ");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;
    
    // Using the formula for monthly payment
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -totalPayments));
    return monthlyPayment;
}

void getMortgageDetails(double *principal, double *annualInterestRate, int *years) {
    printf("Enter the loan amount (principal): ");
    scanf("%lf", principal);
    
    printf("Enter annual interest rate (in percentage): ");
    scanf("%lf", annualInterestRate);
    
    printf("Enter the loan term (in years): ");
    scanf("%d", years);
}

void displayMortgageDetails(double principal, double monthlyPayment, int years) {
    double totalPayment = monthlyPayment * years * 12;
    printf("\n--- Mortgage Summary ---\n");
    printf("Loan Amount: $%.2lf\n", principal);
    printf("Monthly Payment: $%.2lf\n", monthlyPayment);
    printf("Total Payment: $%.2lf\n", totalPayment);
    printf("Total Interest Paid: $%.2lf\n", totalPayment - principal);
    printf("-------------------------\n");
}

int main() {
    int choice;
    double principal, annualInterestRate, monthlyPayment;
    int years;
    
    do {
        displayMenu();
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                getMortgageDetails(&principal, &annualInterestRate, &years);
                monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
                displayMortgageDetails(principal, monthlyPayment, years);
                break;
            case 2:
                printf("Thank you for using the Mortgage Calculator. Goodbye!\n");
                break;
            default:
                printf("Invalid choice, please try again.\n");
                break;
        }
    } while (choice != 2);
    
    return 0;
}