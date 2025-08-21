//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: unmistakable
#include <stdio.h>
#include <math.h>

float calculateMonthlyPayment(float principal, float annualInterestRate, int years) {
    float monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;

    // Using the formula for calculating monthly mortgage payment
    float monthlyPayment = (principal * monthlyInterestRate) / 
                           (1 - pow(1 + monthlyInterestRate, -numberOfPayments));

    return monthlyPayment;
}

float calculateTotalPayment(float monthlyPayment, int years) {
    return monthlyPayment * years * 12;
}

float calculateTotalInterest(float totalPayment, float principal) {
    return totalPayment - principal;
}

void displayResults(float principal, float monthlyPayment, float totalPayment, float totalInterest) {
    printf("\n--- Mortgage Payment Details ---\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment Over Loan Term: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

int main() {
    float principal, annualInterestRate;
    int years;
    
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the following details:\n");

    printf("Principal Amount: $");
    scanf("%f", &principal);
    
    printf("Annual Interest Rate (in percent): ");
    scanf("%f", &annualInterestRate);

    printf("Loan Term (in years): ");
    scanf("%d", &years);

    if (principal <= 0 || annualInterestRate <= 0 || years <= 0) {
        printf("Error: All values must be greater than zero.\n");
        return 1;
    }

    float monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    float totalPayment = calculateTotalPayment(monthlyPayment, years);
    float totalInterest = calculateTotalInterest(totalPayment, principal);

    displayResults(principal, monthlyPayment, totalPayment, totalInterest);

    printf("\nThank you for using the Mortgage Calculator!\n");
    return 0;
}