//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: brave
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 12 / 100; 
    int numberOfPayments = years * 12; 
    return (principal * monthlyInterestRate) / 
           (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
}

// Function to show amortization schedule
void printAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    double monthlyInterestRate = annualInterestRate / 12 / 100; 
    double remainingBalance = principal;

    printf("\nAmortization Schedule:\n");
    printf("------------------------------------------------------------------\n");
    printf("| Month |  Payment  |  Interest  |  Principal |  Remaining Balance |\n");
    printf("------------------------------------------------------------------\n");

    for (int month = 1; month <= years * 12; month++) {
        double interestPayment = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;

        // Print the values in a formatted way
        printf("| %-6d | %9.2f | %10.2f | %10.2f | %17.2f |\n", 
               month, monthlyPayment, interestPayment, principalPayment, remainingBalance);
    }
    
    printf("------------------------------------------------------------------\n");
}

// Main function
int main() {
    double principal;
    double annualInterestRate;
    int years;

    printf("Welcome to the Brave Mortgage Calculator!\n");
    
    // Input principal amount
    printf("Enter the principal loan amount ($): ");
    scanf("%lf", &principal);

    // Input interest rate
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);

    // Input loan tenure
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);
    
    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    
    // Display results
    printf("\nBased on your inputs:\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);

    // Show Amortization Schedule
    printAmortizationSchedule(principal, annualInterestRate, years);

    printf("\nThank you for using the Brave Mortgage Calculator!\n");
    
    return 0;
}