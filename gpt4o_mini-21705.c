//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: protected
#include <stdio.h>
#include <math.h>

#define MAX_YEARS 30

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int numberOfPayments = years * 12;
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
}

// Function to display the amortization schedule
void displayAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double remainingBalance = principal;
    
    printf("\nAmortization Schedule\n");
    printf("-----------------------------------------------------\n");
    printf("Payment #\tPayment\t\tPrincipal Payment\tInterest Payment\tRemaining Balance\n");
    printf("-----------------------------------------------------\n");

    for (int i = 1; i <= years * 12; i++) {
        double interestPayment = remainingBalance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        remainingBalance -= principalPayment;

        printf("%d\t\t%.2f\t\t%.2f\t\t\t%.2f\t\t%.2f\n", 
               i, monthlyPayment, principalPayment, interestPayment, remainingBalance);
    }
}

// Main function
int main() {
    double principal;
    double annualInterestRate;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("--------------------------------------\n");

    // Get user input for the mortgage details
    printf("Enter the principal amount (Loan Amount): $");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (in percentage, e.g., 5 for 5%%): ");
    scanf("%lf", &annualInterestRate);
    printf("Enter the number of years for the mortgage (1 - %d): ", MAX_YEARS);
    scanf("%d", &years);

    if (years < 1 || years > MAX_YEARS) {
        printf("Please enter a valid number of years between 1 and %d.\n", MAX_YEARS);
        return 1;
    }

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    printf("\nMonthly Payment: $%.2f\n", monthlyPayment);

    // Display the amortization schedule
    displayAmortizationSchedule(principal, annualInterestRate, years);

    printf("\nThank you for using the Mortgage Calculator!\n");
    return 0;
}