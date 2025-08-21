//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double numerator = monthlyInterestRate * pow(1 + monthlyInterestRate, numberOfPayments);
    double denominator = pow(1 + monthlyInterestRate, numberOfPayments) - 1;
    return principal * numerator / denominator;
}

// Function to print payment schedule
void printAmortizationSchedule(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double balance = principal;
    
    printf("\nAmortization Schedule:\n");
    printf("---------------------------------------------------------\n");
    printf("Payment No | Payment Amount | Interest Paid | Principal Paid | Remaining Balance\n");
    printf("---------------------------------------------------------\n");
    
    for(int i = 1; i <= numberOfPayments; i++) {
        double interestPayment = balance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        balance -= principalPayment;

        printf("%11d | %14.2f | %12.2f | %14.2f | %16.2f\n", 
               i, monthlyPayment, interestPayment, principalPayment, balance);
    }
    
    printf("---------------------------------------------------------\n");
}

// Main function to drive the mortgage calculator
int main() {
    double principal; // Total amount borrowed
    double annualInterestRate; // Annual interest rate (percentage)
    int years; // Number of years to repay the loan
    
    // User input
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Enter the principal amount (Loan Amount): ");
    scanf("%lf", &principal);
    
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    
    printf("Enter the number of years for the loan: ");
    scanf("%d", &years);
    
    int numberOfPayments = years * 12; // Total number of monthly payments

    // Monthly payment calculation
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    
    // Display payment information
    printf("\nCalculated Monthly Payment: %.2f\n", monthlyPayment);
    printf("Total Payment over %d years: %.2f\n", years, monthlyPayment * numberOfPayments);
    printf("Total Interest Paid: %.2f\n", (monthlyPayment * numberOfPayments) - principal);
    
    // Print amortization schedule
    printAmortizationSchedule(principal, annualInterestRate, numberOfPayments);

    return 0;
}