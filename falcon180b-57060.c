//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interest, int years) {
    double monthlyInterestRate = interest / 1200.0;
    int numberOfPayments = years * 12;
    return (principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -numberOfPayments));
}

// Function to print amortization schedule
void printAmortizationSchedule(double principal, double interest, int years, double monthlyPayment) {
    int i;
    double balance = principal;
    printf("Amortization Schedule\n");
    printf("--------------------\n");
    printf("Month\tPayment\tPrincipal\tInterest\tBalance\n");
    for (i = 1; i <= years * 12; i++) {
        double payment = monthlyPayment;
        double interestPayment = payment - (balance / years * 12);
        balance -= payment;
        printf("%d\t\t$%.2f\t\t$%.2f\t\t$%.2f\t\t$%.2f\n", i, payment, principal / years * 12, interestPayment, balance);
    }
}

int main() {
    double principal, interest, monthlyPayment;
    int years;

    // Get input from user
    printf("Enter principal amount: ");
    scanf("%lf", &principal);
    printf("Enter interest rate (in percentage): ");
    scanf("%lf", &interest);
    printf("Enter number of years: ");
    scanf("%d", &years);

    // Calculate monthly payment
    monthlyPayment = calculateMonthlyPayment(principal, interest, years);

    // Print results
    printf("\nMonthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Payment: $%.2f\n", monthlyPayment * years * 12);
    printf("Total Interest Paid: $%.2f\n", monthlyPayment * years * 12 - principal);

    // Print amortization schedule
    printAmortizationSchedule(principal, interest, years, monthlyPayment);

    return 0;
}