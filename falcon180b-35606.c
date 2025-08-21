//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

/* function to calculate monthly payment */
double mortgage_payment(double P, double r, int n) {
    double payment = (P * r) / (1 - pow(1 + r, -n));
    return payment;
}

/* function to calculate total interest paid */
double total_interest(double P, double r, int n) {
    double payment = (P * r) / (1 - pow(1 + r, -n));
    double total_interest = (payment * n) - P;
    return total_interest;
}

/* function to calculate amortization schedule */
void amortization_schedule(double P, double r, int n) {
    double payment = (P * r) / (1 - pow(1 + r, -n));
    double balance = P;
    int i;

    printf("Amortization Schedule:\n");
    printf("Payment\tBalance\n");

    for (i = 1; i <= n; i++) {
        double interest = (balance * r) / 12;
        double principal = payment - interest;
        balance -= principal;
        printf("%d\t\t%.2f\n", i, balance);
    }

    printf("\nTotal Interest Paid: %.2f\n", total_interest(P, r, n));
}

/* main function */
int main() {
    double principal, rate, monthly_payment;
    int num_months;

    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &rate);

    printf("Enter number of months: ");
    scanf("%d", &num_months);

    monthly_payment = mortgage_payment(principal, rate, num_months);
    printf("Monthly Payment: %.2f\n", monthly_payment);
    amortization_schedule(principal, rate, num_months);

    return 0;
}