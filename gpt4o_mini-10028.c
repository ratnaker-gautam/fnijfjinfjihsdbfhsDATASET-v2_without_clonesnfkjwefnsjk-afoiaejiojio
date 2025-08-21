//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: intelligent
#include <stdio.h>
#include <math.h>

// Function to calculate monthly mortgage payment
double calculateMonthlyPayment(double principal, double annualRate, int years) {
    double monthlyRate = annualRate / 12 / 100;
    int totalPayments = years * 12;
    return (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -totalPayments));
}

// Function to calculate the total cost of the loan
double calculateTotalCost(double monthlyPayment, int years) {
    return monthlyPayment * years * 12;
}

// Function to calculate total interest paid over the loan period
double calculateTotalInterest(double totalCost, double principal) {
    return totalCost - principal;
}

// Function to display the results in a formatted manner
void displayResults(double principal, double annualRate, int years, 
                    double monthlyPayment, double totalCost, double totalInterest) {
    printf("Mortgage Calculator Results:\n");
    printf("----------------------------------\n");
    printf("Loan Amount (Principal): $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annualRate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Cost of Loan: $%.2f\n", totalCost);
    printf("Total Interest Paid: $%.2f\n", totalInterest);
    printf("----------------------------------\n");
}

int main() {
    double principal, annualRate;
    int years;

    // Get input from the user
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the amount of your loan (principal): $");
    scanf("%lf", &principal);
    printf("Please enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualRate);
    printf("Please enter the term of the loan (in years): ");
    scanf("%d", &years);

    // Validate input
    if (principal <= 0 || annualRate <= 0 || years <= 0) {
        printf("Invalid input! Please enter positive values.\n");
        return 1;
    }

    // Calculate monthly payment, total cost, and total interest
    double monthlyPayment = calculateMonthlyPayment(principal, annualRate, years);
    double totalCost = calculateTotalCost(monthlyPayment, years);
    double totalInterest = calculateTotalInterest(totalCost, principal);

    // Display the results
    displayResults(principal, annualRate, years, monthlyPayment, totalCost, totalInterest);

    return 0;
}