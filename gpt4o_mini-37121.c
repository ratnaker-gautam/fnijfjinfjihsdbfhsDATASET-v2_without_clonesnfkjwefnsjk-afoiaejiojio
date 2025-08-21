//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 100 / 12;
    int numberOfPayments = years * 12;
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
}

// Function to validate input: ensures the input is non-negative
int validateInput(double input) {
    return input >= 0;
}

// Function to display the results
void displayResults(double principal, double annualRate, int years, double monthlyPayment) {
    printf("\n--- Mortgage Payment Summary ---\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
}

// Function to get user input with validation
double getUserInput(const char *prompt) {
    double input;
    printf("%s", prompt);
    while (1) {
        if (scanf("%lf", &input) != 1 || !validateInput(input)) {
            printf("Invalid input. Please enter a non-negative number: ");
            while (getchar() != '\n'); // Clear invalid input
        } else {
            break;
        }
    }
    return input;
}

// Function to get loan term from user
int getLoanTermInput(const char *prompt) {
    int term;
    printf("%s", prompt);
    while (1) {
        if (scanf("%d", &term) != 1 || term <= 0) {
            printf("Invalid input. Please enter a positive integer: ");
            while (getchar() != '\n'); // Clear invalid input
        } else {
            break;
        }
    }
    return term;
}

// Main function
int main() {
    printf("Welcome to the Mortgage Calculator!\n");
    
    double principal = getUserInput("Enter the loan amount (principal): $");
    double annualRate = getUserInput("Enter the annual interest rate (in %): ");
    int years = getLoanTermInput("Enter the loan term (in years): ");
    
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    
    displayResults(principal, annualRate, years, monthlyPayment);
    
    return 0;
}