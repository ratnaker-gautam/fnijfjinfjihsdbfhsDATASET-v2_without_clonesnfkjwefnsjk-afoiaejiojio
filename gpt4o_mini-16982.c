//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double principal;
    double annualInterestRate;
    int years;
} Mortgage;

void inputMortgageDetails(Mortgage *mortgage) {
    printf("Enter the principal amount of the loan: ");
    scanf("%lf", &mortgage->principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &mortgage->annualInterestRate);
    printf("Enter the number of years for the loan: ");
    scanf("%d", &mortgage->years);
}

double calculateMonthlyPayment(Mortgage mortgage) {
    double monthlyInterestRate = (mortgage.annualInterestRate / 100) / 12;
    int totalPayments = mortgage.years * 12;
    return (mortgage.principal * monthlyInterestRate * pow(1 + monthlyInterestRate, totalPayments)) 
           / (pow(1 + monthlyInterestRate, totalPayments) - 1);
}

double calculateTotalPayment(double monthlyPayment, int years) {
    return monthlyPayment * years * 12;
}

double calculateTotalInterest(double totalPayment, double principal) {
    return totalPayment - principal;
}

void displayMortgageDetails(Mortgage mortgage, double monthlyPayment, double totalPayment, double totalInterest) {
    printf("\n--- Mortgage Payment Summary ---\n");
    printf("Principal Amount: %.2lf\n", mortgage.principal);
    printf("Annual Interest Rate: %.2lf%%\n", mortgage.annualInterestRate);
    printf("Loan Term: %d years\n", mortgage.years);
    printf("Monthly Payment: %.2lf\n", monthlyPayment);
    printf("Total Payment Over Life of Loan: %.2lf\n", totalPayment);
    printf("Total Interest Paid: %.2lf\n", totalInterest);
    printf("--------------------------------\n");
}

void promptForAdditionalCalculations() {
    int choice;
    printf("\nWould you like to calculate another mortgage? (1 for Yes, 0 for No): ");
    scanf("%d", &choice);
    if (choice == 1) {
        main(); // Recursion to re-run the mortgage calculator
    } else {
        printf("Thank you for using the Mortgage Calculator. Goodbye!\n");
        exit(0);
    }
}

int main() {
    Mortgage mortgage;
    double monthlyPayment, totalPayment, totalInterest;

    while (1) { // Infinite loop for multiple calculations
        inputMortgageDetails(&mortgage);
        monthlyPayment = calculateMonthlyPayment(mortgage);
        totalPayment = calculateTotalPayment(monthlyPayment, mortgage.years);
        totalInterest = calculateTotalInterest(totalPayment, mortgage.principal);
        displayMortgageDetails(mortgage, monthlyPayment, totalPayment, totalInterest);
        promptForAdditionalCalculations();
    }

    return 0;
}