//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interestRate, int term) {
    double monthlyInterestRate = interestRate / 1200;
    double numOfPayments = term * 12;
    double monthlyPayment = (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numOfPayments));
    return monthlyPayment;
}

// Function to calculate total payment
double calculateTotalPayment(double monthlyPayment, int term) {
    double totalPayment = monthlyPayment * term;
    return totalPayment;
}

// Function to calculate total interest paid
double calculateTotalInterest(double monthlyPayment, double principal, int term) {
    double totalPayment = calculateTotalPayment(monthlyPayment, term);
    double totalInterest = totalPayment - principal;
    return totalInterest;
}

int main() {
    double principal;
    double interestRate;
    int term;

    // Get input from user
    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate (in percentage): ");
    scanf("%lf", &interestRate);

    printf("Enter term (in years): ");
    scanf("%d", &term);

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(principal, interestRate, term);
    printf("Monthly payment: $%.2lf\n", monthlyPayment);

    // Calculate total payment
    double totalPayment = calculateTotalPayment(monthlyPayment, term);
    printf("Total payment: $%.2lf\n", totalPayment);

    // Calculate total interest paid
    double totalInterest = calculateTotalInterest(monthlyPayment, principal, term);
    printf("Total interest paid: $%.2lf\n", totalInterest);

    return 0;
}