//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: intelligent
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMortgagePayment(double principal, double interestRate, int years, int months) {
    double payment = (principal * interestRate) / (1 - pow(1 + interestRate, -years * 12));
    return payment;
}

// Function to calculate total interest paid over mortgage term
double calculateTotalInterest(double principal, double interestRate, int years, int months) {
    double monthlyPayment = calculateMortgagePayment(principal, interestRate, years, months);
    double totalInterest = (monthlyPayment * years * 12) - principal;
    return totalInterest;
}

// Function to calculate amortization schedule
void calculateAmortizationSchedule(double principal, double interestRate, int years, int months) {
    double monthlyPayment = calculateMortgagePayment(principal, interestRate, years, months);
    double totalInterest = calculateTotalInterest(principal, interestRate, years, months);
    printf("Amortization Schedule:\n");
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Interest: $%.2f\n", totalInterest);
    printf("Principal: $%.2f\n", principal);
    printf("Payment Breakdown:\n");
    printf("  Principal: $%.2f\n", principal / (years * 12));
    printf("  Interest: $%.2f\n", monthlyPayment - principal / (years * 12));
    printf("  Balance: $%.2f\n", principal - (monthlyPayment - principal / (years * 12)));
}

int main() {
    double principal, interestRate;
    int years, months;

    // Get user input
    printf("Enter principal amount: ");
    scanf("%lf", &principal);
    printf("Enter interest rate: ");
    scanf("%lf", &interestRate);
    printf("Enter number of years (1-30): ");
    scanf("%d", &years);
    printf("Enter number of months (1-12): ");
    scanf("%d", &months);

    // Calculate mortgage payment, total interest, and amortization schedule
    double mortgagePayment = calculateMortgagePayment(principal, interestRate, years, months);
    double totalInterest = calculateTotalInterest(principal, interestRate, years, months);
    calculateAmortizationSchedule(principal, interestRate, years, months);

    return 0;
}