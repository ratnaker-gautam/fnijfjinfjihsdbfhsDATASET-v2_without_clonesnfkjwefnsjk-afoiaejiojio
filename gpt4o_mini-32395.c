//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: accurate
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
}

// Function to display an amortization schedule
void displayAmortizationSchedule(double principal, double annualInterestRate, int numberOfPayments, double monthlyPayment) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double balance = principal;

    printf("\nAmortization Schedule:\n");
    printf("Payment No.\tPayment\t\tInterest\tPrincipal\tBalance\n");
    
    for (int i = 1; i <= numberOfPayments; i++) {
        double interest = balance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interest;
        balance -= principalPayment;
        
        printf("%-12d\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", i, monthlyPayment, interest, principalPayment, balance);
    }
}

// Function to receive user input with validation
double getValidatedInput(const char* prompt) {
    double input;
    int valid;

    do {
        printf("%s", prompt);
        valid = scanf("%lf", &input);
        while(getchar() != '\n'); // Clear input buffer

        if (valid == 0 || input < 0) {
            printf("Invalid input, please enter a non-negative number.\n");
            valid = 0;
        }
    } while (valid == 0);
    
    return input;
}

int main() {
    double principal;
    double annualInterestRate;
    int years, numberOfPayments;
    
    printf("Welcome to the Mortgage Calculator!\n");

    // Get user inputs
    principal = getValidatedInput("Enter the loan amount (principal): ");
    annualInterestRate = getValidatedInput("Enter the annual interest rate (in %): ");
    years = (int)getValidatedInput("Enter the loan term (in years): ");
    numberOfPayments = years * 12; // convert years to months

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    
    // Display mortgage details
    printf("\n--- Mortgage Summary ---\n");
    printf("Loan Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    
    // Display amortization schedule
    displayAmortizationSchedule(principal, annualInterestRate, numberOfPayments, monthlyPayment);

    return 0;
}