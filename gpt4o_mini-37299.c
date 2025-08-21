//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: detailed
#include <stdio.h>
#include <math.h>

void calculateMortgage(float principal, float annualInterestRate, int years) {
    // Convert annual interest rate to monthly and decimal form
    float monthlyInterestRate = (annualInterestRate / 100) / 12;
    // Total number of payments
    int numberOfPayments = years * 12;

    // Monthly payment calculation using the formula
    float monthlyPayment = (principal * monthlyInterestRate) / 
                           (1 - pow(1 + monthlyInterestRate, -numberOfPayments));

    // Total payment over the entire loan life
    float totalPayment = monthlyPayment * numberOfPayments;

    // Total interest paid
    float totalInterest = totalPayment - principal;

    // Display results
    printf("\nCalculating mortgage...\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Term (Years): %d\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

int main() {
    float principal, annualInterestRate;
    int years;

    // User input for mortgage details
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal loan amount (e.g., 250000 for $250,000): ");
    scanf("%f", &principal);

    // Validate principal input
    if (principal <= 0) {
        printf("The loan amount must be greater than zero.\n");
        return 1;
    }

    printf("Please enter the annual interest rate (e.g., 5 for 5%%): ");
    scanf("%f", &annualInterestRate);

    // Validate interest rate input
    if (annualInterestRate < 0) {
        printf("The interest rate cannot be negative.\n");
        return 1;
    }

    printf("Please enter the term of the loan in years (e.g., 30): ");
    scanf("%d", &years);

    // Validate years input
    if (years <= 0) {
        printf("The term of the loan must be greater than zero.\n");
        return 1;
    }

    // Call function to calculate mortgage details
    calculateMortgage(principal, annualInterestRate, years);
    
    return 0;
}