//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: enthusiastic
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMortgage(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -totalPayments));
    return monthlyPayment;
}

// Function to get user input with a prompt
void getInput(double *principal, double *annualInterestRate, int *years) {
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Let's calculate your monthly mortgage payment!\n");

    printf("Enter the principal amount (Loan Amount): $");
    scanf("%lf", principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualInterestRate);
    printf("Enter the duration of the loan (in years): ");
    scanf("%d", years);
}

// Function to display the results
void displayResults(double principal, double annualInterestRate, int years, double monthlyPayment) {
    printf("\nHere are your mortgage calculations:\n");
    printf("-------------------------------------------------\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("-------------------------------------------------\n");
    printf("Thank you for using the Mortgage Calculator! Have a great day!\n");
}

int main() {
    double principal, annualInterestRate;
    int years;

    // Get user inputs
    getInput(&principal, &annualInterestRate, &years);

    // Calculate monthly payment
    double monthlyPayment = calculateMortgage(principal, annualInterestRate, years);

    // Display results
    displayResults(principal, annualInterestRate, years, monthlyPayment);

    return 0;
}