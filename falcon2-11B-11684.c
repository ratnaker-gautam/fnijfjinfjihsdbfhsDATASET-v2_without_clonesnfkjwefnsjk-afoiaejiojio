//Falcon2-11B DATASET v1.0 Category: Mortgage Calculator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the structure to store the mortgage information
struct mortgage {
    double loanAmount;
    double interestRate;
    int loanTerm;
    int paymentsPerYear;
    int years;
};

// Function to calculate the monthly payment for a mortgage
double calculateMonthlyPayment(struct mortgage mortgage) {
    double monthlyInterestRate = mortgage.interestRate / 1200;
    double monthlyLoanAmount = mortgage.loanAmount / 12;
    double monthlyFixedPayment = monthlyLoanAmount * monthlyInterestRate;
    double monthlyVariablePayment = monthlyFixedPayment * (1 + monthlyInterestRate);
    return monthlyFixedPayment + monthlyVariablePayment;
}

// Function to calculate the total interest paid over the loan term
double calculateTotalInterest(struct mortgage mortgage) {
    double monthlyInterestRate = mortgage.interestRate / 1200;
    double monthlyLoanAmount = mortgage.loanAmount / 12;
    double totalInterest = 0;
    for (int i = 1; i <= mortgage.years * 12; i++) {
        totalInterest += monthlyLoanAmount * monthlyInterestRate;
    }
    return totalInterest;
}

int main() {
    // Generate random mortgage parameters
    struct mortgage mortgage;
    mortgage.loanAmount = rand() % 100000 + 10000;
    mortgage.interestRate = rand() % 100 + 1;
    mortgage.loanTerm = rand() % 30 + 1;
    mortgage.paymentsPerYear = rand() % 12 + 1;
    mortgage.years = rand() % 30 + 1;

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(mortgage);
    printf("Monthly Payment: %.2f\n", monthlyPayment);

    // Calculate total interest paid
    double totalInterest = calculateTotalInterest(mortgage);
    printf("Total Interest Paid: %.2f\n", totalInterest);

    return 0;
}