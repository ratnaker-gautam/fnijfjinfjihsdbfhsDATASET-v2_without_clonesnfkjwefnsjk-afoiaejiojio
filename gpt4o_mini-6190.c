//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: realistic
#include <stdio.h>
#include <math.h>

// Function to calculate the monthly mortgage payment
double calculateMortgage(double principal, double annualInterestRate, int years) {
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    int totalPayments = years * 12;
    double denominator = pow(1 + monthlyInterestRate, totalPayments) - 1;
    return (principal * monthlyInterestRate * pow(1 + monthlyInterestRate, totalPayments)) / denominator;
}

// Function to display the mortgage breakdown over time
void displayAmortizationSchedule(double principal, double annualInterestRate, int years) {
    double monthlyPayment = calculateMortgage(principal, annualInterestRate, years);
    double monthlyInterestRate = annualInterestRate / 100 / 12;
    double balance = principal;

    printf("\nAmortization Schedule:\n");
    printf("-----------------------------------------------------\n");
    printf("%-10s %-15s %-15s %-15s %-15s\n", "Payment#", "Principal", "Interest", "TotalPayment", "RemainingBalance");
    printf("-----------------------------------------------------\n");

    for (int i = 1; i <= years * 12; i++) {
        double interest = balance * monthlyInterestRate;
        double principalPayment = monthlyPayment - interest;
        balance -= principalPayment;

        printf("%-10d $%-14.2f $%-14.2f $%-14.2f $%-14.2f\n", i, principalPayment, interest, monthlyPayment, balance > 0 ? balance : 0);
    }

    printf("-----------------------------------------------------\n");
}

int main() {
    double principal, annualInterestRate;
    int years;

    // User input for mortgage details
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the loan amount (Principal): ");
    scanf("%lf", &principal);
    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    printf("Please enter the number of years for the mortgage: ");
    scanf("%d", &years);

    // Calculate and display monthly payment
    double monthlyPayment = calculateMortgage(principal, annualInterestRate, years);
    printf("\nYour monthly mortgage payment is: $%.2f\n", monthlyPayment);

    // Display the amortization schedule
    displayAmortizationSchedule(principal, annualInterestRate, years);

    printf("\nThank you for using the Mortgage Calculator! Have a great day.\n");
    return 0;
}