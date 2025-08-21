//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: imaginative
#include <stdio.h>
#include <math.h>

#define MONTHS_IN_A_YEAR 12

// Function to calculate the monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyInterestRate = annualInterestRate / MONTHS_IN_A_YEAR / 100.0;
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
}

// Function to output the mortgage details
void displayMortgageDetails(double principal, double annualInterestRate, int years) {
    int numberOfPayments = years * MONTHS_IN_A_YEAR;
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    
    printf("\n-- Mortgage Details --\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
}

void printAmortizationSchedule(double principal, double annualInterestRate, int years) {
    int numberOfPayments = years * MONTHS_IN_A_YEAR;
    double monthlyInterestRate = annualInterestRate / MONTHS_IN_A_YEAR / 100.0;
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    
    printf("\n-- Amortization Schedule --\n");
    printf("%-10s %-10s %-10s %-10s %-10s\n", "Payment#", "Principal", "Interest", "TotalPay", "Balance");
    
    double balance = principal;
    
    for (int i = 1; i <= numberOfPayments; i++) {
        double interestPayment = balance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        balance -= principalPayment;
        
        if (balance < 0) balance = 0; // Ensures final balance is not negative
        
        printf("%-10d $%-9.2f $%-9.2f $%-9.2f $%-9.2f\n", 
                i, principalPayment, interestPayment, monthlyPayment, balance);
    }
}

int main() {
    double principal;
    double annualInterestRate;
    int years;

    printf("Welcome to the Enchanted Mortgage Calculator!\n");
    
    // Get user input for the mortgage details
    printf("Enter the principal amount (e.g., 200000): ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (e.g., 4.5 for 4.5%%): ");
    scanf("%lf", &annualInterestRate);

    printf("Enter the number of years for the loan (e.g., 30): ");
    scanf("%d", &years);

    // Display the mortgage details
    displayMortgageDetails(principal, annualInterestRate, years);
    
    // Print the amortization schedule
    printAmortizationSchedule(principal, annualInterestRate, years);

    printf("\nThank you for using the Enchanted Mortgage Calculator!\n");
    
    return 0;
}