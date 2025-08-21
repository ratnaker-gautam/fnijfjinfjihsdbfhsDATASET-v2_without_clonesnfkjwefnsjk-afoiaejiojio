//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculateMonthlyPayment(double principal, double interestRate, int numberOfYears) {
    double monthlyRate = interestRate / 1200;
    double numberOfPayments = numberOfYears * 12;
    double monthlyPayment = (principal * monthlyRate) / (1 - pow(1 + monthlyRate, -numberOfPayments));
    return monthlyPayment;
}

// Function to calculate total interest paid
double calculateTotalInterest(double principal, double monthlyPayment, int numberOfYears) {
    double numberOfPayments = numberOfYears * 12;
    double totalInterest = (monthlyPayment * numberOfPayments) - principal;
    return totalInterest;
}

// Function to calculate amortization schedule
void calculateAmortizationSchedule(double principal, double monthlyPayment, int numberOfYears) {
    double numberOfPayments = numberOfYears * 12;
    double remainingPrincipal = principal;

    printf("Amortization Schedule:\n");
    printf("---------------------------------\n");
    printf("Payment Number | Payment | Principal | Interest | Remaining Principal\n");
    printf("---------------------------------\n");

    for (int i = 1; i <= numberOfPayments; i++) {
        double payment = monthlyPayment;
        double interest = payment - (remainingPrincipal / (numberOfPayments - i));
        double principalPayment = payment - interest;
        remainingPrincipal -= principalPayment;

        printf("%d | $%.2f | $%.2f | $%.2f | $%.2f\n", i, payment, principalPayment, interest, remainingPrincipal);
    }
}

int main() {
    double principal, interestRate, monthlyPayment, totalInterest;
    int numberOfYears;

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (in percentage): ");
    scanf("%lf", &interestRate);

    printf("Enter the number of years: ");
    scanf("%d", &numberOfYears);

    monthlyPayment = calculateMonthlyPayment(principal, interestRate, numberOfYears);
    totalInterest = calculateTotalInterest(principal, monthlyPayment, numberOfYears);

    printf("\nMonthly Payment: $%.2f\n", monthlyPayment);
    printf("Total Interest Paid: $%.2f\n", totalInterest);

    calculateAmortizationSchedule(principal, monthlyPayment, numberOfYears);

    return 0;
}