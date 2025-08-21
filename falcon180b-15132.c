//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

// Function to calculate monthly payments
double calculateMonthlyPayment(double loanAmount, double interestRate, int loanTerm) {
    double monthlyInterestRate = interestRate / 1200;
    double monthlyPayment = loanAmount * monthlyInterestRate / (1 - pow(1 + monthlyInterestRate, -loanTerm));
    return monthlyPayment;
}

// Function to calculate total interest paid
double calculateTotalInterest(double loanAmount, double interestRate, int loanTerm) {
    double monthlyPayment = calculateMonthlyPayment(loanAmount, interestRate, loanTerm);
    double totalInterest = (monthlyPayment * loanTerm) - loanAmount;
    return totalInterest;
}

// Function to calculate total payments
double calculateTotalPayment(double loanAmount, double interestRate, int loanTerm) {
    double monthlyPayment = calculateMonthlyPayment(loanAmount, interestRate, loanTerm);
    double totalPayment = monthlyPayment * loanTerm;
    return totalPayment;
}

int main() {
    double loanAmount, interestRate, totalInterest, totalPayment, monthlyPayment;

    // Get loan amount from user
    printf("Enter the loan amount: ");
    scanf("%lf", &loanAmount);

    // Get interest rate from user
    printf("Enter the interest rate: ");
    scanf("%lf", &interestRate);

    // Get loan term from user
    printf("Enter the loan term (in years): ");
    scanf("%d", &totalInterest);

    // Calculate monthly payment
    monthlyPayment = calculateMonthlyPayment(loanAmount, interestRate, totalInterest);

    // Display results
    printf("\nMonthly Payment: $%.2lf\n", monthlyPayment);
    printf("Total Interest Paid: $%.2lf\n", calculateTotalInterest(loanAmount, interestRate, totalInterest));
    printf("Total Payment: $%.2lf\n", calculateTotalPayment(loanAmount, interestRate, totalInterest));

    return 0;
}