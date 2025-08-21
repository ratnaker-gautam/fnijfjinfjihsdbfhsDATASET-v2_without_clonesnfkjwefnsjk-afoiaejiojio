//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: modular
#include <stdio.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyInterestRate = annualInterestRate / 12.0 / 100.0;
    double denominator = pow((1 + monthlyInterestRate), numberOfPayments) - 1;
    return (principal * monthlyInterestRate * pow((1 + monthlyInterestRate), numberOfPayments)) / denominator;
}

// Function to calculate total payment
double calculateTotalPayment(double monthlyPayment, int numberOfPayments) {
    return monthlyPayment * numberOfPayments;
}

// Function to calculate total interest paid
double calculateTotalInterest(double totalPayment, double principal) {
    return totalPayment - principal;
}

// Function to display mortgage details
void displayMortgageDetails(double principal, double annualInterestRate, int numberOfPayments) {
    double monthlyPayment = calculateMonthlyPayment(principal, annualInterestRate, numberOfPayments);
    double totalPayment = calculateTotalPayment(monthlyPayment, numberOfPayments);
    double totalInterest = calculateTotalInterest(totalPayment, principal);
    
    printf("\n--- Mortgage Details ---\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualInterestRate);
    printf("Number of Payments: %d\n", numberOfPayments);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment: $%.2f\n", totalPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
}

// Function to get user input
void getUserInput(double *principal, double *annualInterestRate, int *numberOfPayments) {
    printf("Enter the principal amount (loan amount): $");
    scanf("%lf", principal);
    
    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", annualInterestRate);
    
    printf("Enter the number of payments (months): ");
    scanf("%d", numberOfPayments);
}

int main() {
    double principal;
    double annualInterestRate;
    int numberOfPayments;

    // Get user inputs
    getUserInput(&principal, &annualInterestRate, &numberOfPayments);

    // Display the mortgage details
    displayMortgageDetails(principal, annualInterestRate, numberOfPayments);

    return 0;
}