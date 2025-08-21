//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: grateful
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("=================================\n");
    printf("   Welcome to the Mortgage Calculator\n");
    printf("   Helping you understand your mortgage!\n");
    printf("=================================\n\n");
}

void getUserInput(double *principal, double *annualInterestRate, int *years) {
    printf("Please enter the principal amount: $");
    scanf("%lf", principal);
    
    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%lf", annualInterestRate);
    
    printf("Please enter the loan term in years: ");
    scanf("%d", years);
    
    printf("\nThank you for providing the information!\n");
}

double calculateMonthlyPayment(double principal, double monthlyInterestRate, int numberOfPayments) {
    if (monthlyInterestRate == 0) return principal / numberOfPayments; // Special case for zero interest

    double denominator = pow(1 + monthlyInterestRate, numberOfPayments) - 1;
    return (principal * monthlyInterestRate * pow(1 + monthlyInterestRate, numberOfPayments)) / denominator;
}

void displayResults(double monthlyPayment, double totalPayment, double totalInterest, int years) {
    printf("\n=================================\n");
    printf("   Mortgage Payment Summary\n");
    printf("=================================\n");
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment over %d years: $%.2f\n", years, totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
    printf("=================================\n");
}

int main() {
    displayWelcomeMessage();

    double principal;
    double annualInterestRate;
    int years;
    
    getUserInput(&principal, &annualInterestRate, &years);

    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int numberOfPayments = years * 12;

    double monthlyPayment = calculateMonthlyPayment(principal, monthlyInterestRate, numberOfPayments);
    double totalPayment = monthlyPayment * numberOfPayments;
    double totalInterest = totalPayment - principal;

    displayResults(monthlyPayment, totalPayment, totalInterest, years);

    return 0;
}