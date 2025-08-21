//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: innovative
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMortgage(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12; // Convert annual rate to monthly and percentage to a decimal
    int totalPayments = years * 12; // Total number of monthly payments
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments)); // Mortgage payment formula
}

// Function to display a detailed mortgage breakdown
void displayMortgageBreakdown(double principal, double annualRate, int years) {
    double monthlyPayment = calculateMortgage(principal, annualRate, years);
    double totalPayment = monthlyPayment * years * 12; // Total amount paid over the loan period
    double totalInterest = totalPayment - principal; // Total interest paid

    printf("-------------------------------------------------\n");
    printf("Mortgage Breakdown:\n");
    printf("-------------------------------------------------\n");
    printf("Loan Amount (Principal): $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment Over %d Years: $%.2f\n", years, totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
    printf("-------------------------------------------------\n");
}

int main() {
    double principal; // Loan amount
    double annualRate; // Annual interest rate
    int years; // Term of loan in years

    // Introduction
    printf("Welcome to the C Mortgage Calculator!\n");
    printf("This tool will help you calculate your mortgage payments.\n");
    printf("-------------------------------------------------\n");

    // User input
    printf("Enter the loan amount (Principal): $");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", &annualRate);
    printf("Enter the loan term (in years): ");
    scanf("%d", &years);

    // Validating input
    if (principal <= 0 || annualRate < 0 || years <= 0) {
        printf("Invalid input. Please ensure all values are greater than zero.\n");
        return 1;
    }

    // Display the mortgage breakdown
    displayMortgageBreakdown(principal, annualRate, years);

    return 0;
}