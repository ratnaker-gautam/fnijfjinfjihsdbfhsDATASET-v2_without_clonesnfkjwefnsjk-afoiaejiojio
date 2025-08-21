//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

struct Mortgage {
    double principal;
    double interestRate;
    int term;
};

double calculateMonthlyPayment(struct Mortgage* mortgage);
double calculateTotalInterest(struct Mortgage* mortgage);
double calculateTotalCost(struct Mortgage* mortgage);

int main() {
    struct Mortgage mortgage;

    printf("Enter the principal amount: ");
    scanf("%lf", &mortgage.principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &mortgage.interestRate);

    printf("Enter the term (in years): ");
    scanf("%d", &mortgage.term);

    double monthlyPayment = calculateMonthlyPayment(&mortgage);
    double totalInterest = calculateTotalInterest(&mortgage);
    double totalCost = calculateTotalCost(&mortgage);

    printf("Monthly payment: $%.2lf\n", monthlyPayment);
    printf("Total interest paid: $%.2lf\n", totalInterest);
    printf("Total cost of mortgage: $%.2lf\n", totalCost);

    return 0;
}

double calculateMonthlyPayment(struct Mortgage* mortgage) {
    double monthlyInterestRate = mortgage->interestRate / 1200;
    double termInMonths = mortgage->term * 12;

    return (mortgage->principal * monthlyInterestRate) / (1 - pow(1 + monthlyInterestRate, -termInMonths));
}

double calculateTotalInterest(struct Mortgage* mortgage) {
    double monthlyPayment = calculateMonthlyPayment(mortgage);
    double termInMonths = mortgage->term * 12;

    return (termInMonths * monthlyPayment) - mortgage->principal;
}

double calculateTotalCost(struct Mortgage* mortgage) {
    double totalInterest = calculateTotalInterest(mortgage);

    return mortgage->principal + totalInterest;
}