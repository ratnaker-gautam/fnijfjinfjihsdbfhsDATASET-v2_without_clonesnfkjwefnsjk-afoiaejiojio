//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>

void calculateMortgage(double principal, double annualInterestRate, int years) {
    // Convert annual interest rate to monthly and also to a decimal
    double monthlyInterestRate = (annualInterestRate / 100) / 12;
    int totalMonths = years * 12;

    // Calculate monthly payment using the formula
    double monthlyPayment;
    if (annualInterestRate == 0) {
        // If interest rate is 0, simply divide principal by number of months
        monthlyPayment = principal / totalMonths;
    } else {
        monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -totalMonths));
    }

    // Calculate total payment over the loan period
    double totalPayment = monthlyPayment * totalMonths;

    // Print out the results
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment over %d years: $%.2f\n", years, totalPayment);
}

int main() {
    double principal;
    double annualInterestRate;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount (loan amount): ");
    scanf("%lf", &principal);
    
    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualInterestRate);
    
    printf("Please enter the term of the loan in years: ");
    scanf("%d", &years);

    // Validate user input
    if (principal <= 0 || annualInterestRate < 0 || years <= 0) {
        printf("Error: Please enter valid positive values.\n");
        return 1;
    }

    // Call the function to calculate mortgage details
    calculateMortgage(principal, annualInterestRate, years);

    return 0;
}