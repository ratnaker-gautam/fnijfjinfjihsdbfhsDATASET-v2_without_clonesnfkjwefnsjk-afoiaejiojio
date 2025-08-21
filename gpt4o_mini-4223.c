//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;

    if (annualInterestRate == 0) {
        return principal / numberOfPayments; // Handle zero interest case
    }

    double monthlyPayment = (principal * monthlyInterestRate) / 
                            (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    return monthlyPayment;
}

// Function to display the mortgage summary
void displayMortgageSummary(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    double totalPayment = monthlyPayment * years * 12;
    double totalInterest = totalPayment - principal;

    printf("\n--- Mortgage Summary ---\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment Over %d Years: $%.2f\n", years, totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

// Function to check for valid input
int getValidInput(const char* prompt, double* input) {
    char buffer[100];

    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
            char* endptr;
            *input = strtod(buffer, &endptr);
            // Check for valid input: must not be empty and must not contain invalid characters
            if (endptr != buffer && *endptr == '\n') {
                return 1; // Valid input
            }
        }
        printf("Invalid input. Please try again.\n");
    }
}

// Main function
int main() {
    double principal = 0.0;
    double annualInterestRate = 0.0;
    int years = 0;

    printf("Welcome to the Mortgage Calculator\n");

    // Get loan principal
    getValidInput("Enter the loan principal amount ($): ", &principal);
    
    // Get annual interest rate
    getValidInput("Enter the annual interest rate (in %): ", &annualInterestRate);
    
    // Get loan term in years
    while (1) {
        printf("Enter the loan term (in years): ");
        if (scanf("%d", &years) == 1 && years > 0) {
            break; // Valid input
        } else {
            printf("Invalid input. Please enter a positive integer.\n");
            // Clear the input buffer
            while(getchar() != '\n');
        }
    }
    
    displayMortgageSummary(principal, annualInterestRate, years);

    return 0;
}