//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double amount;
    int years;
    double interest;
} Mortgage;

Mortgage createMortgage(double amount, int years, double interest) {
    Mortgage mortgage;
    mortgage.amount = amount;
    mortgage.years = years;
    mortgage.interest = interest;
    return mortgage;
}

double calculateMonthlyPayment(Mortgage mortgage) {
    double monthlyInterest = mortgage.interest / (12 * 100);
    double monthlyPayment = (mortgage.amount * monthlyInterest) / (1 - pow(1 + monthlyInterest, -mortgage.years * 12));
    return monthlyPayment;
}

double calculateTotalInterest(Mortgage mortgage) {
    double monthlyPayment = calculateMonthlyPayment(mortgage);
    double totalInterest = (mortgage.amount * mortgage.years * 12) - (mortgage.amount * (1 - pow(1 + mortgage.interest / (12 * 100), -mortgage.years * 12)));
    return totalInterest;
}

void printMortgageSummary(Mortgage mortgage) {
    printf("Monthly Payment: $%.2f\n", calculateMonthlyPayment(mortgage));
    printf("Total Interest: $%.2f\n", calculateTotalInterest(mortgage));
}

int main() {
    double amount, interest;
    int years;

    printf("Enter the mortgage amount: ");
    scanf("%lf", &amount);

    printf("Enter the number of years: ");
    scanf("%d", &years);

    printf("Enter the interest rate: ");
    scanf("%lf", &interest);

    Mortgage mortgage = createMortgage(amount, years, interest);
    printMortgageSummary(mortgage);

    return 0;
}