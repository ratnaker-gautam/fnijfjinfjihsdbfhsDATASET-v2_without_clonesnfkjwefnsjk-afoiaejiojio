//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: intelligent
#include <stdio.h>
#include <math.h>

void displayIntro() {
    printf("Welcome to the Mortgage Calculator!\n");
    printf("This program will help you estimate your monthly mortgage payment.\n");
    printf("Let's get started!\n\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    double monthlyPayment;

    monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

void displayResults(double principal, double annualRate, int years, double monthlyPayment) {
    int totalPayments = years * 12;
    double totalPayment = monthlyPayment * totalPayments;
    double totalInterest = totalPayment - principal;

    printf("\nMortgage Details:\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment Over %d Years: $%.2f\n", years, totalPayment);
    printf("Total Interest Paid: $%.2f\n\n", totalInterest);
}

int main() {
    double principal, annualRate;
    int years;

    displayIntro();

    printf("Please enter the principal amount (loan amount): $");
    scanf("%lf", &principal);

    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualRate);

    printf("Please enter the loan term in years: ");
    scanf("%d", &years);

    if (principal <= 0 || annualRate < 0 || years <= 0) {
        printf("Invalid input. Please ensure all entered values are positive.\n");
        return 1;
    }

    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    displayResults(principal, annualRate, years, monthlyPayment);

    printf("Thank you for using the Mortgage Calculator! Have a great day!\n");
    return 0;
}