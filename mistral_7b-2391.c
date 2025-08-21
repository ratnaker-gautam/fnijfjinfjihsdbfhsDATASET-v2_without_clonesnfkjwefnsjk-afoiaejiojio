//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define MAX_MONTHS 360
#define MIN_PERCENT 1
#define MAX_PERCENT 100

struct mortgage {
    double principal;
    double annualInterestRate;
    int numberOfPayments;
};

void calculateMortgage(struct mortgage* mortgage) {
    mortgage->numberOfPayments = MAX_MONTHS;

    mortgage->annualInterestRate = mortgage->annualInterestRate / 100.0;
    double monthlyInterestRate = pow(1 + mortgage->annualInterestRate, -1.0 / 12.0);

    mortgage->principal = mortgage->principal / (1 - pow(monthlyInterestRate, mortgage->numberOfPayments));

    double monthlyPayment = mortgage->principal * monthlyInterestRate * mortgage->annualInterestRate;
    mortgage->principal -= monthlyPayment;

    printf("Month\tPayment\tInterest\tPrincipal\n");

    for (int i = 0; i < mortgage->numberOfPayments; i++) {
        double interest = monthlyPayment * mortgage->annualInterestRate;
        double principalPayment = monthlyPayment - interest;
        mortgage->principal -= principalPayment;

        printf("%d\t%.2f\t%.2f\t%.2f\n", i + 1, monthlyPayment, interest, principalPayment);
    }
}

int main(void) {
    struct mortgage mortgage;
    double userInput;

    printf("Enter the mortgage amount: ");
    scanf("%lf", &mortgage.principal);

    printf("Enter the annual interest rate: ");
    scanf("%lf", &mortgage.annualInterestRate);

    mortgage.annualInterestRate = mortgage.annualInterestRate >= MIN_PERCENT && mortgage.annualInterestRate <= MAX_PERCENT
                                  ? mortgage.annualInterestRate
                                  : (mortgage.annualInterestRate > MAX_PERCENT
                                     ? MAX_PERCENT
                                     : MIN_PERCENT);

    calculateMortgage(&mortgage);

    return 0;
}