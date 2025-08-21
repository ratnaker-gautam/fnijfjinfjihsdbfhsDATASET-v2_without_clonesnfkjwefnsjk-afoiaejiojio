//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: peaceful
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 12 / 100;
    int totalPayments = years * 12;
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -totalPayments));
}

// Function to display amortization schedule
void displayAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    double remainingBalance = principal;
    double monthlyInterestRate = annualInterestRate / 12 / 100;

    printf("\nAmortization Schedule:\n");
    printf("-------------------------------------\n");
    printf("Payment# | Interest | Principal | Balance\n");
    printf("-------------------------------------\n");

    for (int i = 1; i <= years * 12; i++) {
        double interest = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interest;
        remainingBalance -= principalPayment;

        printf("%9d | %8.2f | %9.2f | %8.2f\n", i, interest, principalPayment, remainingBalance > 0 ? remainingBalance : 0);
    }
    printf("-------------------------------------\n");
    printf("Total Paid: %.2f\n", monthlyPayment * years * 12);
}

// Function to take user input and calculate mortgage details peacefully
void mortgageCalculator() {
    double principal, annualInterestRate;
    int years;

    printf("Welcome to the Tranquil Mortgage Calculator.\n");
    printf("Let's find a path to your home ownership.\n\n");

    printf("Enter the principal loan amount: $");
    if (scanf("%lf", &principal) <= 0 || principal <= 0) {
        printf("Please enter a positive number for the principal amount.\n");
        return;
    }
    
    printf("Enter the annual interest rate (in percentage): ");
    if (scanf("%lf", &annualInterestRate) <= 0 || annualInterestRate < 0) {
        printf("Please enter a non-negative number for the interest rate.\n");
        return;
    }
    
    printf("Enter the number of years to repay the loan: ");
    if (scanf("%d", &years) <= 0 || years <= 0) {
        printf("Please enter a positive number for the number of years.\n");
        return;
    }

    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    
    printf("\nYour monthly payment will be: $%.2f\n", monthlyPayment);
    displayAmortizationSchedule(principal, annualInterestRate, years);
}

int main() {
    mortgageCalculator();
    return 0;
}