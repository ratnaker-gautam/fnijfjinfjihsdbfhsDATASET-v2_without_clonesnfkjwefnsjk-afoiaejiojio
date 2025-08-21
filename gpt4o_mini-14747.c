//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: introspective
#include <stdio.h>
#include <math.h>

void displayIntroduction() {
    printf("Welcome to the Mortgage Calculator!\n");
    printf("This program will help you determine your monthly mortgage payment.\n");
    printf("You will need to provide the loan amount, interest rate, and term of the loan (in years).\n\n");
}

float calculateMonthlyPayment(float principal, float annualInterestRate, int numberOfPayments) {
    float monthlyInterestRate = annualInterestRate / 100 / 12;
    if (monthlyInterestRate == 0) {
        return principal / numberOfPayments; // Avoid division by zero if interest rate is 0%
    }
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
}

void displayResults(float monthlyPayment) {
    printf("\nYour monthly mortgage payment is: $%.2f\n", monthlyPayment);
}

void displayGoodbyeMessage() {
    printf("\nThank you for using the Mortgage Calculator. Goodbye!\n");
}

int main() {
    float principal;
    float annualInterestRate;
    int termYears;
    
    displayIntroduction();

    // Input: Loan amount (principal)
    printf("Enter the loan amount (principal): ");
    while (scanf("%f", &principal) != 1 || principal <= 0) {
        printf("Invalid input. Please enter a positive number for the loan amount: ");
        while (getchar() != '\n'); // Clear input buffer
    }

    // Input: Annual interest rate
    printf("Enter the annual interest rate (in %%): ");
    while (scanf("%f", &annualInterestRate) != 1 || annualInterestRate < 0) {
        printf("Invalid input. Please enter a non-negative number for the interest rate: ");
        while (getchar() != '\n'); // Clear input buffer
    }

    // Input: Term (years)
    printf("Enter the term of the loan (in years): ");
    while (scanf("%d", &termYears) != 1 || termYears <= 0) {
        printf("Invalid input. Please enter a positive number for the term in years: ");
        while (getchar() != '\n'); // Clear input buffer
    }

    int numberOfPayments = termYears * 12; // Total number of payments

    float monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
  
    displayResults(monthlyPayment);
    displayGoodbyeMessage();

    return 0;
}