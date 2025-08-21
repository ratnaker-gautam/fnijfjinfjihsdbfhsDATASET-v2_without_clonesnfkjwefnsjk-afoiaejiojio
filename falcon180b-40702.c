//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double loanAmount, double interestRate, int term) {
    double monthlyRate = interestRate / 1200;
    double numPayments = term * 12;
    double monthlyPayment = (loanAmount * monthlyRate) / (1 - pow(1 + monthlyRate, -numPayments));
    return monthlyPayment;
}

// Function to calculate total interest paid
double calculateTotalInterest(double loanAmount, double interestRate, int term) {
    double monthlyRate = interestRate / 1200;
    double numPayments = term * 12;
    double monthlyPayment = (loanAmount * monthlyRate) / (1 - pow(1 + monthlyRate, -numPayments));
    double totalInterest = (monthlyPayment * numPayments) - loanAmount;
    return totalInterest;
}

// Function to calculate amortization schedule
void calculateAmortizationSchedule(double loanAmount, double interestRate, int term) {
    double monthlyRate = interestRate / 1200;
    double numPayments = term * 12;
    double monthlyPayment = (loanAmount * monthlyRate) / (1 - pow(1 + monthlyRate, -numPayments));
    double balance = loanAmount;

    printf("Amortization Schedule:\n");
    printf("Payment #\tMonthly Payment\tInterest\tPrincipal\tBalance\n");
    for (int i = 1; i <= numPayments; i++) {
        double interest = balance * monthlyRate;
        double principal = monthlyPayment - interest;
        balance -= principal;
        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", i, monthlyPayment, interest, principal, balance);
    }
}

int main() {
    double loanAmount, interestRate, term;

    printf("Enter loan amount: ");
    scanf("%lf", &loanAmount);

    printf("Enter interest rate (as a percentage): ");
    scanf("%lf", &interestRate);

    printf("Enter loan term (in years): ");
    scanf("%d", &term);

    double monthlyPayment = calculateMonthlyPayment(loanAmount, interestRate, term);
    double totalInterest = calculateTotalInterest(loanAmount, interestRate, term);

    printf("\nMonthly payment: %.2f\n", monthlyPayment);
    printf("Total interest paid: %.2f\n", totalInterest);

    calculateAmortizationSchedule(loanAmount, interestRate, term);

    return 0;
}