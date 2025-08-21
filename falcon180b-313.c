//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

// Function prototypes
double calculateMonthlyPayment(double loanAmount, double interestRate, int loanTerm);
double calculateTotalInterest(double loanAmount, double interestRate, int loanTerm);
double calculateTotalCost(double loanAmount, double interestRate, int loanTerm);

int main() {
    double loanAmount, interestRate, monthlyPayment, totalInterest, totalCost;
    int loanTerm;

    // Get user input
    printf("Enter loan amount: ");
    scanf("%lf", &loanAmount);

    printf("Enter interest rate: ");
    scanf("%lf", &interestRate);

    printf("Enter loan term (in years): ");
    scanf("%d", &loanTerm);

    // Calculate monthly payment
    monthlyPayment = calculateMonthlyPayment(loanAmount, interestRate, loanTerm);

    // Calculate total interest
    totalInterest = calculateTotalInterest(loanAmount, interestRate, loanTerm);

    // Calculate total cost
    totalCost = calculateTotalCost(loanAmount, interestRate, loanTerm);

    // Print results
    printf("Monthly payment: $%.2lf\n", monthlyPayment);
    printf("Total interest: $%.2lf\n", totalInterest);
    printf("Total cost: $%.2lf\n", totalCost);

    return 0;
}

// Function to calculate monthly payment
double calculateMonthlyPayment(double loanAmount, double interestRate, int loanTerm) {
    double monthlyRate, monthlyPayment;

    // Calculate monthly rate
    monthlyRate = interestRate / 12;

    // Calculate monthly payment
    monthlyPayment = (loanAmount * monthlyRate) / (1 - pow(1 + monthlyRate, -loanTerm));

    return monthlyPayment;
}

// Function to calculate total interest
double calculateTotalInterest(double loanAmount, double interestRate, int loanTerm) {
    double monthlyRate, monthlyPayment, totalInterest;

    // Calculate monthly rate
    monthlyRate = interestRate / 12;

    // Calculate monthly payment
    monthlyPayment = (loanAmount * monthlyRate) / (1 - pow(1 + monthlyRate, -loanTerm));

    // Calculate total interest
    totalInterest = (monthlyPayment * loanTerm) - loanAmount;

    return totalInterest;
}

// Function to calculate total cost
double calculateTotalCost(double loanAmount, double interestRate, int loanTerm) {
    double monthlyRate, monthlyPayment, totalInterest, totalCost;

    // Calculate monthly rate
    monthlyRate = interestRate / 12;

    // Calculate monthly payment
    monthlyPayment = (loanAmount * monthlyRate) / (1 - pow(1 + monthlyRate, -loanTerm));

    // Calculate total interest
    totalInterest = (monthlyPayment * loanTerm) - loanAmount;

    // Calculate total cost
    totalCost = loanAmount + totalInterest;

    return totalCost;
}