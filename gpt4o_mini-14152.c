//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: imaginative
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("***************************************\n");
    printf("** Welcome to the Magical Mortgage **\n");
    printf("** Calculator of Dreams!           **\n");
    printf("***************************************\n\n");
}

void displayMortgageDetails(float principal, float interest, int years, float monthlyPayment) {
    printf("\nHere's Your Mortgage Summary:\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", interest);
    printf("Loan Term: %d Years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment: $%.2f\n", monthlyPayment * years * 12);
    printf("Total Interest Paid: $%.2f\n", (monthlyPayment * years * 12) - principal);
}

float calculateMonthlyPayment(float principal, float annualInterestRate, int years) {
    float monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;
    
    float monthlyPayment = (principal * monthlyInterestRate) 
                           / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return monthlyPayment;
}

void collectLoanDetails(float *principal, float *annualInterestRate, int *years) {
    printf("Enter the principal loan amount: $");
    scanf("%f", principal);
    printf("Enter the annual interest rate (in %%): ");
    scanf("%f", annualInterestRate);
    printf("Enter the loan term in years: ");
    scanf("%d", years);
}

void displayGoodbyeMessage() {
    printf("\nThank you for using the Magical Mortgage Calculator of Dreams!\n");
    printf("Wishing you happiness and prosperity!\n");
    printf("***************************************\n");
}

int main() {
    displayWelcomeMessage();

    float principal;
    float annualInterestRate;
    int years;

    collectLoanDetails(&principal, &annualInterestRate, &years);
    
    float monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    
    displayMortgageDetails(principal, annualInterestRate, years, monthlyPayment);

    displayGoodbyeMessage();

    return 0;
}