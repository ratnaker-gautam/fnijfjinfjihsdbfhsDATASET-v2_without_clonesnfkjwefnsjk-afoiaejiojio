//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the main function
int main(void) {

    // Declare variables
    double loanAmount, interestRate, term, monthlyPayment, totalInterest, totalPayment;

    // Initialize variables
    loanAmount = 0;
    interestRate = 0;
    term = 0;
    monthlyPayment = 0;
    totalInterest = 0;
    totalPayment = 0;

    // Get user input for loan amount
    printf("Enter the loan amount: ");
    scanf("%lf", &loanAmount);

    // Get user input for interest rate
    printf("Enter the interest rate: ");
    scanf("%lf", &interestRate);

    // Get user input for loan term
    printf("Enter the loan term (in years): ");
    scanf("%lf", &term);

    // Calculate monthly payment
    monthlyPayment = (loanAmount * interestRate) / (1 - pow(1 + interestRate, -term * 12));

    // Calculate total interest
    totalInterest = monthlyPayment * term * 12 - loanAmount;

    // Calculate total payment
    totalPayment = monthlyPayment * term * 12;

    // Print results
    printf("\nMortgage Summary:\n");
    printf("--------------------\n");
    printf("Loan Amount: $%.2lf\n", loanAmount);
    printf("Interest Rate: %.2lf%%\n", interestRate * 100);
    printf("Loan Term: %.2lf years\n", term);
    printf("Monthly Payment: $%.2lf\n", monthlyPayment);
    printf("Total Interest: $%.2lf\n", totalInterest);
    printf("Total Payment: $%.2lf\n", totalPayment);

    return 0;
}