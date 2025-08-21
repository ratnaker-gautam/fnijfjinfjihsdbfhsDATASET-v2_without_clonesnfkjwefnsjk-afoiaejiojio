//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: unmistakable
#include <stdio.h>
#include <math.h>

// Define the mortgage calculator function
void mortgageCalculator(double principal, double interestRate, int years, int months, int downPayment) {
    // Calculate the monthly interest rate
    double monthlyInterestRate = interestRate / 1200;

    // Calculate the monthly payment
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -years * 12 - months));

    // Calculate the total payment
    double totalPayment = monthlyPayment * (years * 12 + months);

    // Calculate the down payment
    double downPaymentAmount = downPayment / 100 * principal;

    // Calculate the loan amount
    double loanAmount = principal - downPaymentAmount;

    // Print the results
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment: $%.2f\n", totalPayment);
    printf("Down Payment: $%.2f\n", downPaymentAmount);
    printf("Loan Amount: $%.2f\n", loanAmount);
}

// Main function
int main() {
    // Get user input
    double principal, interestRate;
    int years, months, downPayment;

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &interestRate);

    printf("Enter the number of years: ");
    scanf("%d", &years);

    printf("Enter the number of months: ");
    scanf("%d", &months);

    printf("Enter the down payment amount: ");
    scanf("%d", &downPayment);

    // Call the mortgage calculator function
    mortgageCalculator(principal, interestRate, years, months, downPayment);

    return 0;
}