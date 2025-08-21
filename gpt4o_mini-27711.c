//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Alan Turing
#include <stdio.h>
#include <math.h>

void calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;
    
    // Calculate monthly payment using the formula
    double monthlyPayment = (principal * monthlyInterestRate) /
                            (1 - pow(1 + monthlyInterestRate, -numberOfPayments));

    printf("Your monthly payment is: %.2f\n", monthlyPayment);
}

void displayAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;

    double remainingBalance = principal;
    double totalInterest = 0;

    printf("\nAmortization Schedule:\n");
    printf("Payment# \tPrincipal \tInterest \tRemaining Balance\n");

    for (int i = 1; i <= numberOfPayments; i++) {
        double interestPayment = remainingBalance * monthlyInterestRate;
        double principalPayment = (remainingBalance * monthlyInterestRate) /
                                  (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
        principalPayment = (i == numberOfPayments) ? remainingBalance : principalPayment; // Adjust for last payment
        
        remainingBalance -= principalPayment;
        totalInterest += interestPayment;

        printf("%d \t\t%.2f \t%.2f \t%.2f\n", i, principalPayment, interestPayment, remainingBalance);
    }

    printf("\nTotal Interest Paid: %.2f\n", totalInterest);
}

void getUserInputAndCalculate() {
    double principal;
    double annualInterestRate;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the loan amount (Principal): ");
    scanf("%lf", &principal);
    
    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    
    printf("Please enter the number of years for the loan: ");
    scanf("%d", &years);

    calculateMonthlyPayment(principal, annualInterestRate, years);
    displayAmortizationSchedule(principal, annualInterestRate, years);
}

int main() {
    getUserInputAndCalculate();
    return 0;
}