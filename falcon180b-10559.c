//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: visionary
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interestRate, int numberOfPayments) {
    double monthlyInterestRate;
    monthlyInterestRate = interestRate / 1200.0;
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
}

// Function to calculate total interest paid
double calculateTotalInterest(double principal, double interestRate, int numberOfPayments) {
    double monthlyInterestRate;
    monthlyInterestRate = interestRate / 1200.0;
    double monthlyPayment;
    monthlyPayment = principal * monthlyInterestRate / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    double totalInterest;
    totalInterest = (monthlyPayment * numberOfPayments) - principal;
    return totalInterest;
}

// Function to calculate amortization schedule
void calculateAmortizationSchedule(double principal, double interestRate, int numberOfPayments) {
    double monthlyInterestRate;
    monthlyInterestRate = interestRate / 1200.0;
    double monthlyPayment;
    monthlyPayment = principal * monthlyInterestRate / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
    double balance;
    balance = principal;
    int paymentNumber;
    for (paymentNumber = 1; paymentNumber <= numberOfPayments; paymentNumber++) {
        double interestPaid;
        interestPaid = monthlyPayment - (balance * monthlyInterestRate);
        double principalPaid;
        principalPaid = monthlyPayment - interestPaid;
        balance -= principalPaid;
        printf("Payment %d: $%.2f ($%.2f interest, $%.2f principal)\n", paymentNumber, monthlyPayment, interestPaid, principalPaid);
    }
}

int main() {
    double principal;
    double interestRate;
    int numberOfPayments;
    printf("Enter principal amount: ");
    scanf("%lf", &principal);
    printf("Enter interest rate: ");
    scanf("%lf", &interestRate);
    printf("Enter number of payments: ");
    scanf("%d", &numberOfPayments);
    double monthlyPayment;
    monthlyPayment = calculateMonthlyPayment(principal, interestRate, numberOfPayments);
    printf("Monthly payment: $%.2f\n", monthlyPayment);
    double totalInterest;
    totalInterest = calculateTotalInterest(principal, interestRate, numberOfPayments);
    printf("Total interest paid: $%.2f\n", totalInterest);
    printf("Amortization schedule:\n");
    calculateAmortizationSchedule(principal, interestRate, numberOfPayments);
    return 0;
}