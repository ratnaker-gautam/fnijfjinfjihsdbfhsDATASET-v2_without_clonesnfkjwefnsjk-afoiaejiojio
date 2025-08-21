//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: unmistakable
#include <stdio.h>
#include <math.h>

#define MAX_MORTGAGE_TERM 30
#define MIN_MORTGAGE_TERM 5
#define MAX_MORTGAGE_AMOUNT 10000000
#define MIN_MORTGAGE_AMOUNT 1000
#define MAX_INTEREST_RATE 20
#define MIN_INTEREST_RATE 1

int main() {
    int mortgageTerm;
    double mortgageAmount, interestRate, monthlyPayment;
    double totalInterest, totalCost;

    printf("Welcome to the Mortgage Calculator!\n\n");

    // Get user input for mortgage amount
    printf("Enter the mortgage amount: ");
    scanf("%lf", &mortgageAmount);

    // Validate mortgage amount
    if (mortgageAmount < MIN_MORTGAGE_AMOUNT || mortgageAmount > MAX_MORTGAGE_AMOUNT) {
        printf("Error: Invalid mortgage amount. Please enter a value between %d and %d.\n", MIN_MORTGAGE_AMOUNT, MAX_MORTGAGE_AMOUNT);
        return 1;
    }

    // Get user input for mortgage term
    printf("Enter the mortgage term (in years): ");
    scanf("%d", &mortgageTerm);

    // Validate mortgage term
    if (mortgageTerm < MIN_MORTGAGE_TERM || mortgageTerm > MAX_MORTGAGE_TERM) {
        printf("Error: Invalid mortgage term. Please enter a value between %d and %d.\n", MIN_MORTGAGE_TERM, MAX_MORTGAGE_TERM);
        return 1;
    }

    // Get user input for interest rate
    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &interestRate);

    // Validate interest rate
    if (interestRate < MIN_INTEREST_RATE || interestRate > MAX_INTEREST_RATE) {
        printf("Error: Invalid interest rate. Please enter a value between %d and %d.\n", MIN_INTEREST_RATE, MAX_INTEREST_RATE);
        return 1;
    }

    // Calculate monthly payment
    monthlyPayment = (mortgageAmount * interestRate / 100) / (1 - pow(1 + interestRate / 100, -mortgageTerm * 12));

    // Calculate total interest
    totalInterest = mortgageAmount * (monthlyPayment * mortgageTerm * 12) - mortgageAmount;

    // Calculate total cost
    totalCost = mortgageAmount + totalInterest;

    // Print results
    printf("\nMonthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Interest: $%.2f\n", totalInterest);
    printf("Total Cost: $%.2f\n", totalCost);

    return 0;
}