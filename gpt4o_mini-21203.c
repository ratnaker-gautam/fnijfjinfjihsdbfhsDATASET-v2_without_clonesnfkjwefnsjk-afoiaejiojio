//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: expert-level
#include <stdio.h>
#include <math.h>

#define MONTHS_IN_YEAR 12

void calculateMonthlyPayment(double principal, double annualRate, int years, double *monthlyPayment) {
    double monthlyRate = annualRate / MONTHS_IN_YEAR / 100;
    int numberOfPayments = years * MONTHS_IN_YEAR;

    if (annualRate == 0) {
        *monthlyPayment = principal / numberOfPayments;
    } else {
        *monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    }
}

void calculateTotalPayment(double monthlyPayment, int years, double *totalPayment) {
    int numberOfPayments = years * MONTHS_IN_YEAR;
    *totalPayment = monthlyPayment * numberOfPayments;
}

void calculateTotalInterest(double totalPayment, double principal, double *totalInterest) {
    *totalInterest = totalPayment - principal;
}

void displayAmortizationSchedule(double principal, double monthlyPayment, double annualRate, int years) {
    double monthlyRate = annualRate / MONTHS_IN_YEAR / 100;
    double balance = principal;
    double interestPayment, principalPayment;

    printf("\nAmortization Schedule:\n");
    printf("Payment No.\tPrincipal Paid\tInterest Paid\tRemaining Balance\n");

    for (int paymentNumber = 1; paymentNumber <= years * MONTHS_IN_YEAR; paymentNumber++) {
        interestPayment = balance * monthlyRate;
        principalPayment = monthlyPayment - interestPayment;
        balance -= principalPayment;

        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\n", paymentNumber, principalPayment, interestPayment, balance);
    }
}

int main() {
    double principal, annualRate, monthlyPayment, totalPayment, totalInterest;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");

    // Input section
    printf("Enter the loan amount (principal): ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", &annualRate);

    printf("Enter the loan term (in years): ");
    scanf("%d", &years);

    // Calculation section
    calculateMonthlyPayment(principal, annualRate, years, &monthlyPayment);
    calculateTotalPayment(monthlyPayment, years, &totalPayment);
    calculateTotalInterest(totalPayment, principal, &totalInterest);

    // Results display
    printf("\nMonthly Payment: %.2f\n", monthlyPayment);
    printf("Total Payment over %d years: %.2f\n", years, totalPayment);
    printf("Total Interest Paid: %.2f\n", totalInterest);

    displayAmortizationSchedule(principal, monthlyPayment, annualRate, years);
    
    return 0;
}