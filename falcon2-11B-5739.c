//Falcon2-11B DATASET v1.0 Category: Mortgage Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

double calculateMonthlyPayment(double loanAmount, double interestRate, int loanTerm) {
    double monthlyInterestRate = interestRate / 12.0;
    double monthlyPayment = loanAmount * monthlyInterestRate * pow((1 + monthlyInterestRate), loanTerm * 12);
    return monthlyPayment;
}

void displayTotalInterestPaid(double loanAmount, double interestRate, int loanTerm) {
    double totalInterest = loanAmount * interestRate * loanTerm * 12;
    printf("Total interest paid over the loan term: %.2f\n", totalInterest);
}

int main() {
    double loanAmount, interestRate, loanTerm;
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the loan amount:\n");
    if (scanf("%lf", &loanAmount)!= 1) {
        printf("Invalid loan amount entered. Exiting program.\n");
        return 1;
    }
    if (loanAmount <= 0) {
        printf("Loan amount must be a positive number. Exiting program.\n");
        return 1;
    }
    printf("Please enter the interest rate (in decimal form):\n");
    if (scanf("%lf", &interestRate)!= 1) {
        printf("Invalid interest rate entered. Exiting program.\n");
        return 1;
    }
    if (interestRate <= 0 || interestRate >= 1) {
        printf("Interest rate must be a positive number between 0 and 1. Exiting program.\n");
        return 1;
    }
    printf("Please enter the loan term in months:\n");
    if (scanf("%d", &loanTerm)!= 1) {
        printf("Invalid loan term entered. Exiting program.\n");
        return 1;
    }
    if (loanTerm <= 0) {
        printf("Loan term must be a positive number. Exiting program.\n");
        return 1;
    }

    double monthlyPayment = calculateMonthlyPayment(loanAmount, interestRate, loanTerm);
    printf("Monthly payment: %.2f\n", monthlyPayment);
    displayTotalInterestPaid(loanAmount, interestRate, loanTerm);

    return 0;
}