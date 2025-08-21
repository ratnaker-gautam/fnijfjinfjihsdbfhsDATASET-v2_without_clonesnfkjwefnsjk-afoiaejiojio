//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: systematic
#include <stdio.h>
#include <math.h>

void displayInstructions() {
    printf("Welcome to the Mortgage Calculator!\n");
    printf("This program will help you calculate your monthly mortgage payment based on the loan amount,\n");
    printf("annual interest rate, and loan term in years.\n\n");
}

double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;

    double denominator = pow((1 + monthlyInterestRate), numberOfPayments) - 1;

    if (denominator == 0) {
        return 0; // Handle edge case where denominator is zero
    }

    return (principal * monthlyInterestRate * pow((1 + monthlyInterestRate), numberOfPayments)) / denominator;
}

void getInput(double *principal, double *annualInterestRate, int *years) {
    printf("Enter the loan amount (Principal): ");
    scanf("%lf", principal);

    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualInterestRate);

    printf("Enter the loan term (years): ");
    scanf("%d", years);
}

void displayResults(double principal, double annualInterestRate, int years, double monthlyPayment) {
    printf("\nLoan Amount (Principal): $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n\n", monthlyPayment);
}

void calculateAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double remainingBalance = principal;
    
    printf("Amortization Schedule:\n");
    printf("----------------------------------------------------------\n");
    printf("| Payment No | Principal Paid | Interest Paid | Remaining Balance |\n");
    printf("----------------------------------------------------------\n");

    for (int paymentNumber = 1; paymentNumber <= years * 12; paymentNumber++) {
        double interestPayment = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;

        printf("| %-11d | $%-14.2f | $%-12.2f | $%-16.2f |\n",
                paymentNumber, principalPayment, interestPayment, remainingBalance);
    }
    printf("----------------------------------------------------------\n");
}

int main() {
    double principal, annualInterestRate;
    int years;

    displayInstructions();
    getInput(&principal, &annualInterestRate, &years);

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    displayResults(principal, annualInterestRate, years, monthlyPayment);

    // Display amortization schedule
    calculateAmortizationSchedule(principal, annualInterestRate, years);

    return 0;
}