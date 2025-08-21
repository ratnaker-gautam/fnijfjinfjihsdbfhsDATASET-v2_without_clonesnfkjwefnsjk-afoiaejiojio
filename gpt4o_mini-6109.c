//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: lively
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("=======================================\n");
    printf("       Welcome to Mortgage Calculator!  \n");
    printf("=======================================\n");
    printf("Let's help you calculate your monthly mortgage payment!\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int totalPayments = years * 12;
    double monthlyPayment;

    // The formula for monthly payment on a fixed-rate mortgage
    monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
    return monthlyPayment;
}

void getInput(double *principal, double *annualRate, int *years) {
    printf("Enter the principal loan amount (e.g., 250000 for $250,000): ");
    scanf("%lf", principal);
    printf("Enter the annual interest rate (in percentage, e.g., 5 for 5%%): ");
    scanf("%lf", annualRate);
    printf("Enter the length of the loan term (in years, e.g., 30 for 30 years): ");
    scanf("%d", years);
}

void displayResult(double monthlyPayment, int years) {
    printf("=======================================\n");
    printf("Results:\n");
    printf("Your monthly mortgage payment for a %d year loan is: $%.2f\n", years, monthlyPayment);
    printf("=======================================\n");
}

void exitMessage() {
    printf("Thank you for using the Mortgage Calculator!\n");
    printf("Wishing you happiness and success in your home buying journey!\n");
}

int main() {
    double principal, annualRate;
    int years;

    displayWelcomeMessage();
    getInput(&principal, &annualRate, &years);
    
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    displayResult(monthlyPayment, years);
    
    exitMessage();
    return 0;
}