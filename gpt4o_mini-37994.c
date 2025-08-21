//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: multivariable
#include <stdio.h>
#include <math.h>

// Function prototypes
double calculateMonthlyPayment(double principal, double annualInterestRate, int years);
double calculateTotalPayment(double monthlyPayment, int years);
double calculateTotalInterest(double totalPayment, double principal);

int main() {
    double principal, annualInterestRate, monthlyPayment, totalPayment, totalInterest;
    int years;

    // User input for mortgage details
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal loan amount: $");
    scanf("%lf", &principal);
    
    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    
    printf("Please enter the loan term (in years): ");
    scanf("%d", &years);

    // Calculate monthly payment
    monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    
    // Calculate total payment and total interest
    totalPayment = calculateTotalPayment(monthlyPayment, years);
    totalInterest = calculateTotalInterest(totalPayment, principal);

    // Display results to the user
    printf("\n--- Mortgage Details ---\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment over %d years: $%.2f\n", years, totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
    
    return 0;
}

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int totalMonths = years * 12;
    
    // Calculate monthly payment using formula
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -totalMonths));
}

// Function to calculate total payment
double calculateTotalPayment(double monthlyPayment, int years) {
    return monthlyPayment * years * 12;
}

// Function to calculate total interest paid
double calculateTotalInterest(double totalPayment, double principal) {
    return totalPayment - principal;
}