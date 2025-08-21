//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define PI 3.14159265358979323846

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interestRate, int term) {
    double monthlyInterestRate = interestRate / 1200;
    double numPayments = (double)term * 12;
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numPayments));
    return monthlyPayment;
}

// Function to calculate total interest paid
double calculateTotalInterest(double principal, double interestRate, int term) {
    double monthlyInterestRate = interestRate / 1200;
    double numPayments = (double)term * 12;
    double totalInterest = (principal * monthlyInterestRate * numPayments) - principal;
    return totalInterest;
}

// Function to calculate total cost of mortgage
double calculateTotalCost(double principal, double interestRate, int term) {
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, term);
    double totalInterest = calculateTotalInterest(principal, interestRate, term);
    double totalCost = (monthlyPayment * term) + totalInterest;
    return totalCost;
}

int main() {
    double principal;
    double interestRate;
    int term;

    // Prompt user for input
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &interestRate);

    printf("Enter the term of the mortgage (in years): ");
    scanf("%d", &term);

    // Calculate monthly payment, total interest, and total cost
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, term);
    double totalInterest = calculateTotalInterest(principal, interestRate, term);
    double totalCost = calculateTotalCost(principal, interestRate, term);

    // Print results
    printf("Monthly Payment: $%.2lf\n", monthlyPayment);
    printf("Total Interest Paid: $%.2lf\n", totalInterest);
    printf("Total Cost of Mortgage: $%.2lf\n", totalCost);

    return 0;
}