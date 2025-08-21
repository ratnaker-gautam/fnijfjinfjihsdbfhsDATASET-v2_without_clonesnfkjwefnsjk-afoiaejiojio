//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <math.h>

void displayInstructions() {
    printf("Welcome to the Mortgage Calculator!\n");
    printf("This program will help you compute your monthly mortgage payments.\n");
    printf("Please enter the following details:\n");
    printf("1. Loan Amount (Principal)\n");
    printf("2. Annual Interest Rate (as a percentage)\n");
    printf("3. Loan Term (in years)\n");
}

float computeMonthlyInterestRate(float annualRate) {
    return (annualRate / 100) / 12;
}

int computeNumberOfPayments(int years) {
    return years * 12;
}

float calculateMonthlyPayment(float principal, float monthlyRate, int numberOfPayments) {
    if (monthlyRate == 0) {
        return principal / numberOfPayments; // Handle the zero interest case
    }
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
}

void displayResult(float principal, float annualRate, int years, float monthlyPayment) {
    printf("\nMortgage details:\n");
    printf("Principal: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
}

int main() {
    float principal = 0.0f;
    float annualRate = 0.0f;
    int years = 0;

    displayInstructions();

    printf("\nEnter Loan Amount: ");
    scanf("%f", &principal);
    printf("Enter Annual Interest Rate: ");
    scanf("%f", &annualRate);
    printf("Enter Loan Term in years: ");
    scanf("%d", &years);

    float monthlyRate = computeMonthlyInterestRate(annualRate);
    int numberOfPayments = computeNumberOfPayments(years);
    float monthlyPayment = calculateMonthlyPayment(principal, monthlyRate, numberOfPayments);
    
    displayResult(principal, annualRate, years, monthlyPayment);

    return 0;
}