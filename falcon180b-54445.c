//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define function prototypes
void calculateMortgagePayment(double principal, double interestRate, double term, double *payment);
void printMortgageSummary(double principal, double interestRate, double term, double payment);

int main() {
    double principal, interestRate, term, payment;

    // Get user input for principal, interest rate, and term
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (as a decimal): ");
    scanf("%lf", &interestRate);

    printf("Enter the term of the mortgage in years: ");
    scanf("%lf", &term);

    // Calculate the monthly mortgage payment
    calculateMortgagePayment(principal, interestRate, term, &payment);

    // Print the mortgage summary
    printf("\nMortgage Summary:\n");
    printf("Principal: $%.2lf\n", principal);
    printf("Interest Rate: %.2lf%%\n", interestRate * 100);
    printf("Term: %d years\n", (int)term);
    printf("Monthly Payment: $%.2lf\n", payment);

    return 0;
}

// Function to calculate the mortgage payment
void calculateMortgagePayment(double principal, double interestRate, double term, double *payment) {
    // Formula to calculate mortgage payment:
    // P = L[c(1 + c)^n]/[(1 + c)^n - 1]
    // where P is the monthly payment, L is the principal, c is the interest rate,
    // and n is the term of the mortgage in months

    // Convert annual interest rate to monthly interest rate
    interestRate /= 12;

    // Calculate the number of monthly payments
    int numPayments = (int)(term * 12);

    // Calculate the mortgage payment
    double numerator = pow(1 + interestRate, numPayments) * principal;
    double denominator = (1 + interestRate) * numPayments - 1;
    *payment = numerator / denominator;
}

// Function to print the mortgage summary
void printMortgageSummary(double principal, double interestRate, double term, double payment) {
    printf("Principal: $%.2lf\n", principal);
    printf("Interest Rate: %.2lf%%\n", interestRate * 100);
    printf("Term: %d years\n", (int)term);
    printf("Monthly Payment: $%.2lf\n", payment);
}