//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    if (annualInterestRate == 0) {
        return principal / numberOfPayments; // If interest rate is zero, simple division
    } else {
        double monthlyInterestRate = annualInterestRate / 100 / 12; // Convert annual rate to monthly
        return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    }
}

// Function to validate user input
int validateInput(double value) {
    return value >= 0; // Value should be non-negative
}

// Function to clear input buffer
void clearInputBuffer() {
    while (getchar() != '\n'); // Discard invalid input
}

int main() {
    double principal = 0.0;
    double annualInterestRate = 0.0;
    int loanTermYears = 0;
    int numberOfPayments = 0;
    double monthlyPayment = 0.0;

    printf("Welcome to the Mortgage Calculator!\n");

    // Input Principal Amount
    printf("Enter the principal amount (loan amount in dollars): ");
    while (1) {
        if (scanf("%lf", &principal) != 1 || !validateInput(principal)) {
            printf("Invalid input. Please enter a positive number for principal amount.\n");
            clearInputBuffer(); // Clear the input buffer
            printf("Enter the principal amount (loan amount in dollars): ");
        } else {
            break; // Valid input
        }
    }

    // Input Annual Interest Rate
    printf("Enter the annual interest rate (as a percentage, e.g., 5.0 for 5%%): ");
    while (1) {
        if (scanf("%lf", &annualInterestRate) != 1 || !validateInput(annualInterestRate)) {
            printf("Invalid input. Please enter a non-negative number for annual interest rate.\n");
            clearInputBuffer();
            printf("Enter the annual interest rate (as a percentage): ");
        } else {
            break; // Valid input
        }
    }

    // Input Loan Term in Years
    printf("Enter the loan term (in years): ");
    while (1) {
        if (scanf("%d", &loanTermYears) != 1 || loanTermYears <= 0) {
            printf("Invalid input. Please enter a positive integer for loan term.\n");
            clearInputBuffer();
            printf("Enter the loan term (in years): ");
        } else {
            break; // Valid input
        }
    }

    // Calculate total number of payments
    numberOfPayments = loanTermYears * 12; // Monthly payments

    // Calculate monthly mortgage payment
    monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);

    // Display results
    printf("\nYour monthly mortgage payment is: $%.2f\n", monthlyPayment);
    printf("Details of your mortgage:\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years\n", loanTermYears);
    printf("Total Payments: %d\n", numberOfPayments);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);

    return 0;
}