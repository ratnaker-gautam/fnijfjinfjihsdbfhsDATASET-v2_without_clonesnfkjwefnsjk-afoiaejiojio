//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: future-proof
#include <stdio.h>
#include <math.h>

// Function prototypes
void displayWelcomeMessage();
double calculateMonthlyPayment(double principal, double annualInterestRate, int loanTerm);
void displayResults(double monthlyPayment);

int main() {
    double principal;
    double annualInterestRate;
    int loanTerm;

    displayWelcomeMessage();

    printf("Enter the loan amount (Principal): ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);

    printf("Enter the loan term (in years): ");
    scanf("%d", &loanTerm);

    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, loanTerm);

    displayResults(monthlyPayment);

    return 0;
}

// Function to display a welcome message
void displayWelcomeMessage() {
    printf("===================================\n");
    printf("      Welcome to the Mortgage      \n");
    printf("        Calculator Program         \n");
    printf("===================================\n");
    printf("This program will help you calculate\n");
    printf("your monthly mortgage payment based\n");
    printf("on your inputs for Principal, \n");
    printf("Annual Interest Rate, and Loan Term.\n\n");
}

// Function to calculate the monthly payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int loanTerm) {
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int numberOfPayments = loanTerm * 12;

    // Prevent division by zero
    if (annualInterestRate == 0) {
        return principal / numberOfPayments;
    }

    // Monthly payment calculation using the formula
    double monthlyPayment = (principal * monthlyInterestRate) /
                            (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return monthlyPayment;
}

// Function to display the results
void displayResults(double monthlyPayment) {
    printf("\n===================================\n");
    printf("    Monthly Payment Calculation    \n");
    printf("===================================\n");
    printf("Your estimated monthly payment is: $%.2f\n", monthlyPayment);
    printf("===================================\n");
}