//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants
#define MONTHS_IN_YEAR 12
#define PERCENT_TO_DECIMAL 0.01

// Declare the functions
double calculateMonthlyPayment(double principal, double annualInterestRate, int loanTermInYears);
double calculateTotalInterestPaid(double principal, double annualInterestRate, int loanTermInYears);

// Define the main function
int main() {

    // Declare the variables
    double principal;
    double annualInterestRate;
    int loanTermInYears;
    double monthlyPayment;
    double totalInterestPaid;

    // Get the input from the user
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);
    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", &annualInterestRate);
    printf("Enter the loan term in years: ");
    scanf("%d", &loanTermInYears);

    // Calculate the monthly payment
    monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, loanTermInYears);

    // Calculate the total interest paid
    totalInterestPaid = calculateTotalInterestPaid(principal, annualInterestRate, loanTermInYears);

    // Print the results
    printf("The monthly payment is: $%.2f\n", monthlyPayment);
    printf("The total interest paid is: $%.2f\n", totalInterestPaid);

    return 0;
}

// Define the calculateMonthlyPayment function
double calculateMonthlyPayment(double principal, double annualInterestRate, int loanTermInYears) {

    // Convert the annual interest rate to a monthly interest rate
    double monthlyInterestRate = annualInterestRate * PERCENT_TO_DECIMAL / MONTHS_IN_YEAR;

    // Calculate the monthly payment
    double monthlyPayment = principal * (monthlyInterestRate / (1 - pow(1 + monthlyInterestRate, -loanTermInYears * MONTHS_IN_YEAR)));

    return monthlyPayment;
}

// Define the calculateTotalInterestPaid function
double calculateTotalInterestPaid(double principal, double annualInterestRate, int loanTermInYears) {

    // Calculate the monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, loanTermInYears);

    // Calculate the total interest paid
    double totalInterestPaid = (monthlyPayment * loanTermInYears * MONTHS_IN_YEAR) - principal;

    return totalInterestPaid;
}