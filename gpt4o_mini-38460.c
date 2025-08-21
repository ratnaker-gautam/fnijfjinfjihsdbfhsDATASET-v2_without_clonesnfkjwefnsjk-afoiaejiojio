//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: creative
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMortgage(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;
    double monthlyPayment = (principal * monthlyInterestRate) / 
                            (1 - pow((1 + monthlyInterestRate), -numberOfPayments));
    return monthlyPayment;
}

// Function to display the mortgage details
void displayMortgageDetails(double principal, double monthlyPayment, int years, double totalCost) {
    printf("\n---- Mortgage Details ----\n");
    printf("Loan Amount (Principal): $%.2f\n", principal);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Cost over %d years: $%.2f\n", years, totalCost);
}

// Function to display the payment schedule (amortization table)
void displayAmortizationSchedule(double principal, double monthlyPayment, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double remainingBalance = principal;
    
    printf("\n---- Amortization Schedule ----\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "Payment#", "Principal", "Interest", "Total", "Balance");

    for (int i = 1; i <= years * 12; i++) {
        double interestPayment = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;

        // Print each payment detail
        printf("%-10d $%-10.2f $%-10.2f $%-10.2f $%-10.2f\n", 
               i, principalPayment, interestPayment, monthlyPayment, remainingBalance);
    }
}

int main() {
    double principal;
    double annualInterestRate;
    int years;

    printf("Welcome to the C Mortgage Calculator!\n");
    printf("**************************************\n");
    
    // User input for principal amount
    printf("Enter the loan amount (Principal): $");
    scanf("%lf", &principal);
    
    // User input for annual interest rate
    printf("Enter the annual interest rate (e.g. 5 for 5%%): ");
    scanf("%lf", &annualInterestRate);
    
    // User input for loan term in years
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);
    
    // Calculate the monthly payment
    double monthlyPayment = calculateMortgage(principal, annualInterestRate, years);
    
    // Calculate total cost over the period
    double totalCost = monthlyPayment * years * 12;

    // Display mortgage details
    displayMortgageDetails(principal, monthlyPayment, years, totalCost);
    
    // Display amortization schedule
    displayAmortizationSchedule(principal, monthlyPayment, annualInterestRate, years);
    
    printf("**************************************\n");
    printf("Thank you for using the C Mortgage Calculator!\n");
    
    return 0;
}