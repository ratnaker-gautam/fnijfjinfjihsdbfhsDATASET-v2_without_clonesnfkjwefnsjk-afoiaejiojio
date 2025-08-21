//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: mathematical
#include <stdio.h>
#include <math.h>

// Function declarations
double calculateMonthlyPayment(double principal, double annualInterestRate, int termInYears);
void displayAmortizationSchedule(double principal, double monthlyPayment, double annualInterestRate, int termInYears);

int main() {
    double principal; // Total loan amount
    double annualInterestRate; // Annual interest rate as a percentage
    int termInYears; // Loan term in years

    // User input for mortgage details
    printf("Welcome to the Mortgage Calculator!\n");
    
    printf("Enter the principal amount (loan amount): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    
    printf("Enter the term of the loan (in years): ");
    scanf("%d", &termInYears);
    
    // Convert annual interest rate to decimal and calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, termInYears);
    
    // Display the results
    printf("\nCalculating mortgage details...\n");
    printf("Monthly Payment: %.2f\n", monthlyPayment);
    
    // Display amortization schedule
    displayAmortizationSchedule(principal, monthlyPayment, annualInterestRate, termInYears);
    
    return 0;
}

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int termInYears) {
    double monthlyInterestRate = (annualInterestRate / 100.0) / 12.0; // Monthly interest rate
    int numberOfPayments = termInYears * 12; // Total number of monthly payments
    
    // Mortgage formula to calculate monthly payment
    double monthlyPayment = (principal * monthlyInterestRate) / 
                             (1 - pow((1 + monthlyInterestRate), -numberOfPayments));

    return monthlyPayment;
}

// Function to display amortization schedule
void displayAmortizationSchedule(double principal, double monthlyPayment, double annualInterestRate, int termInYears) {
    double remainingBalance = principal; // Remaining balance of the loan
    double monthlyInterestRate = (annualInterestRate / 100.0) / 12.0; // Monthly interest rate
    int numberOfPayments = termInYears * 12; // Total number of payments

    printf("\nAmortization Schedule:\n");
    printf("------------------------------------------------------\n");
    printf(" Month | Payment | Interest Paid | Principal Paid | Remaining Balance\n");
    printf("------------------------------------------------------\n");
    
    for (int month = 1; month <= numberOfPayments; month++) {
        double interestPaid = remainingBalance * monthlyInterestRate; // Interest component
        double principalPaid = monthlyPayment - interestPaid; // Principal component
        
        // Update remaining balance
        remainingBalance -= principalPaid;

        // Display each month's breakdown
        printf("  %3d  |  %.2f  |     %.2f     |    %.2f      |     %.2f\n", 
               month, monthlyPayment, interestPaid, principalPaid, remainingBalance);
    }
    
    printf("------------------------------------------------------\n");
    printf("Total Payments Made: %.2f\n", monthlyPayment * numberOfPayments);
    printf("Total Interest Paid: %.2f\n", (monthlyPayment * numberOfPayments) - principal);
}