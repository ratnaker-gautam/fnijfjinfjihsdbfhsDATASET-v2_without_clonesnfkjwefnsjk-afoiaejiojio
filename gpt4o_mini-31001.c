//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: enthusiastic
#include <stdio.h>
#include <math.h>

void displayWelcomeMessage() {
    printf("=====================================\n");
    printf("      Welcome to the Mortgage Calculator!\n");
    printf("=====================================\n");
}

void displayInstructions() {
    printf("This program will help you calculate your monthly mortgage payment.\n");
    printf("Please enter the following information:\n");
}

double calculateMonthlyPayment(double principal, double annualRate, int termYears) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = termYears * 12;

    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

void getUserInput(double *principal, double *annualRate, int *termYears) {
    printf("Enter the loan amount (Principal): $");
    scanf("%lf", principal);

    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annualRate);

    printf("Enter the loan term (in years): ");
    scanf("%d", termYears);
}

void displayResults(double principal, double monthlyPayment, int termYears) {
    printf("=====================================\n");
    printf("            Mortgage Summary\n");
    printf("=====================================\n");
    printf("Loan Amount (Principal): $%.2f\n", principal);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Loan Term: %d years\n", termYears);
    printf("=====================================\n");
}

int main() {
    double principal, annualRate, monthlyPayment;
    int termYears;

    displayWelcomeMessage();
    displayInstructions();
    getUserInput(&principal, &annualRate, &termYears);

    // Calculate monthly payment
    monthlyPayment = calculateMonthlyPayment(principal, annualRate, termYears);

    // Display the result
    displayResults(principal, monthlyPayment, termYears);

    printf("Thank you for using the Mortgage Calculator!\n");
    printf("Have a great day!\n");
    return 0;
}