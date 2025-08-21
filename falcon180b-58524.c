//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double loanAmount, double interestRate, double termInYears) {
    double monthlyRate = (interestRate / 100) / 12;
    double numberOfPayments = termInYears * 12;
    double payment = (loanAmount * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return payment;
}

// Function to calculate total interest paid
double calculateTotalInterest(double loanAmount, double interestRate, double termInYears) {
    double monthlyRate = (interestRate / 100) / 12;
    double numberOfPayments = termInYears * 12;
    double payment = (loanAmount * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    double totalInterest = (payment * numberOfPayments) - loanAmount;
    return totalInterest;
}

// Function to calculate amortization schedule
void calculateAmortizationSchedule(double loanAmount, double interestRate, double termInYears) {
    double monthlyRate = (interestRate / 100) / 12;
    double numberOfPayments = termInYears * 12;
    double payment = (loanAmount * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    double balance = loanAmount;

    printf("Amortization Schedule:\n");
    printf("Payment\tBalance\n");

    for (int i = 0; i < numberOfPayments; i++) {
        double principal = payment - (balance * monthlyRate);
        balance -= principal;
        printf("%d\t\t%.2f\n", i+1, balance);
    }
}

int main() {
    double loanAmount, interestRate, termInYears;

    // Get user input for loan amount, interest rate, and term in years
    printf("Enter loan amount: ");
    scanf("%lf", &loanAmount);

    printf("Enter interest rate: ");
    scanf("%lf", &interestRate);

    printf("Enter term in years: ");
    scanf("%lf", &termInYears);

    // Calculate monthly payment
    double monthlyPayment = calculateMonthlyPayment(loanAmount, interestRate, termInYears);
    printf("Monthly payment: $%.2f\n", monthlyPayment);

    // Calculate total interest paid
    double totalInterest = calculateTotalInterest(loanAmount, interestRate, termInYears);
    printf("Total interest paid: $%.2f\n", totalInterest);

    // Print amortization schedule
    calculateAmortizationSchedule(loanAmount, interestRate, termInYears);

    return 0;
}