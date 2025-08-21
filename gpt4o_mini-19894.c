//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: all-encompassing
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;

    return (principal * monthlyInterestRate) /
           (1 - pow(1 + monthlyInterestRate, -totalPayments));
}

// Function to display repayment schedule
void displayAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    double balance = principal;
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    
    printf("\nAmortization Schedule:\n");
    printf("------------------------------------------------------------\n");
    printf("Payment No.\tPayment\t\tPrincipal\tInterest\tBalance\n");
    printf("------------------------------------------------------------\n");
    
    for (int i = 1; i <= years * 12; i++) {
        double interestPayment = balance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interestPayment;
        balance -= principalPayment;

        printf("%-12d\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n",
               i, monthlyPayment, principalPayment, interestPayment, balance);
    }
    
    printf("------------------------------------------------------------\n");
}


// Function to get user input
void getUserInput(double *principal, double *annualInterestRate, int *years) {
    printf("Welcome to the Mortgage Calculator!\n");
    printf("-----------------------------------------------\n");

    printf("Enter the loan amount (principal): ");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (in percent): ");
    scanf("%lf", annualInterestRate);

    printf("Enter the number of years for repayment: ");
    scanf("%d", years);
}

int main() {
    double principal;
    double annualInterestRate;
    int years;

    // Get user input
    getUserInput(&principal, &annualInterestRate, &years);

    // Calculate Monthly Payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, years);
    
    // Display the results
    printf("\nMonthly Payment: %.2f\n", monthlyPayment);
    
    // Display repayment schedule
    displayAmortizationSchedule(principal, annualInterestRate, years);

    printf("\nThank you for using the Mortgage Calculator!\n");

    return 0;
}