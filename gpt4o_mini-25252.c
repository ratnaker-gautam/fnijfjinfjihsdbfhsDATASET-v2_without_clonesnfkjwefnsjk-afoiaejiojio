//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: surprised
#include <stdio.h>
#include <math.h>

void displayIntro() {
    printf("Welcome to the Super-Duper Mortgage Calculator!\n");
    printf("Are you ready to uncover the secrets of your mortgage?\n");
    printf("Let's get started!\n\n");
}

void getMortgageDetails(double *principal, double *annualInterestRate, int *years) {
    printf("Enter the principal amount (loan): $");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualInterestRate);
    
    printf("Enter the number of years for the loan: ");
    scanf("%d", years);
}

double calculateMonthlyInterestRate(double annualInterestRate) {
    return (annualInterestRate / 100) / 12;
}

int calculateNumberOfPayments(int years) {
    return years * 12;
}

double calculateMonthlyPayment(double principal, double monthlyInterestRate, int numberOfPayments) {
    if (monthlyInterestRate == 0) {
        return principal / numberOfPayments;
    }
    double monthlyPayment = (principal * monthlyInterestRate) / 
                            (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return monthlyPayment;
}

void displayResult(double monthlyPayment, int years, double principal) {
    printf("\nCalculating...\n");
    printf("After some magical calculations, here is the result: \n");
    printf("For a loan amount of $%.2f over %d years:\n", principal, years);
    printf("Your monthly payment will be: $%.2f\n", monthlyPayment);
}

void displayAmortizationSchedule(double principal, double monthlyPayment, double monthlyInterestRate, int numberOfPayments) {
    printf("\nAmortization Schedule:\n");
    printf("Month\tPrincipal\tInterest\tRemaining Balance\n");

    double remainingBalance = principal;

    for (int month = 1; month <= numberOfPayments; month++) {
        double interestPayment = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;

        printf("%d\t$%.2f\t$%.2f\t$%.2f\n", 
            month, 
            principalPayment, 
            interestPayment, 
            remainingBalance > 0 ? remainingBalance : 0.00);
    }
}

int main() {
    double principal, annualInterestRate, monthlyInterestRate, monthlyPayment;
    int years, numberOfPayments;

    displayIntro();

    getMortgageDetails(&principal, &annualInterestRate, &years);
    
    monthlyInterestRate = calculateMonthlyInterestRate(annualInterestRate);
    numberOfPayments = calculateNumberOfPayments(years);

    monthlyPayment = calculateMonthlyPayment(principal, monthlyInterestRate, numberOfPayments);
    
    displayResult(monthlyPayment, years, principal);
    displayAmortizationSchedule(principal, monthlyPayment, monthlyInterestRate, numberOfPayments);

    printf("\nWow! You've just unlocked the mystery of your mortgage. Isn't that amazing?\n");
    printf("Thank you for using the Super-Duper Mortgage Calculator!\n");

    return 0;
}