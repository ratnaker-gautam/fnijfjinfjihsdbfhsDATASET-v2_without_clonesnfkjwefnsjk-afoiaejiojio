//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: shape shifting
#include <stdio.h>
#include <math.h>

// Define function prototypes
double calculateMonthlyPayment(double principal, double interest, int term);
double calculateTotalInterest(double principal, double interest, int term);
double calculateTotalCost(double principal, double interest, int term);

int main() {
    double principal, interest, term;

    // Get inputs from user
    printf("Enter principal amount: $");
    scanf("%lf", &principal);

    printf("Enter interest rate (in percentage): ");
    scanf("%lf", &interest);

    printf("Enter term (in years): ");
    scanf("%d", &term);

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, interest, term);

    // Calculate total interest
    double totalInterest = calculateTotalInterest(principal, interest, term);

    // Calculate total cost
    double totalCost = calculateTotalCost(principal, interest, term);

    // Print results
    printf("\nMonthly payment: $%.2lf\n", monthlyPayment);
    printf("Total interest: $%.2lf\n", totalInterest);
    printf("Total cost: $%.2lf\n", totalCost);

    return 0;
}

// Calculate monthly payment
double calculateMonthlyPayment(double principal, double interest, int term) {
    double monthlyInterestRate = interest / 12;
    double termInMonths = term * 12;

    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -termInMonths));
}

// Calculate total interest
double calculateTotalInterest(double principal, double interest, int term) {
    double monthlyPayment = calculateMonthlyPayment(principal, interest, term);

    return (monthlyPayment * term) - principal;
}

// Calculate total cost
double calculateTotalCost(double principal, double interest, int term) {
    double totalInterest = calculateTotalInterest(principal, interest, term);
    double totalCost = principal + totalInterest;

    return totalCost;
}