//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double principal;
    double annual_rate;
    int term_years;
} Mortgage;

double calculate_monthly_rate(Mortgage mortgage);
double calculate_monthly_payment(Mortgage mortgage);

int main() {
    Mortgage my_mortgage;
    double monthly_payment;

    printf("Enter loan amount: ");
    scanf("%lf", &my_mortgage.principal);

    printf("Enter annual interest rate: ");
    scanf("%lf", &my_mortgage.annual_rate);

    printf("Enter term in years: ");
    scanf("%d", &my_mortgage.term_years);

    my_mortgage.annual_rate /= 100.0; // convert to decimal

    monthly_payment = calculate_monthly_payment(my_mortgage);

    printf("Monthly mortgage payment: $%.2f\n", monthly_payment);

    return 0;
}

double calculate_monthly_rate(Mortgage mortgage) {
    double monthly_rate;

    monthly_rate = pow(1 + mortgage.annual_rate, 1.0 / 12.0);

    return monthly_rate;
}

double calculate_monthly_payment(Mortgage mortgage) {
    double monthly_rate, monthly_payment;

    monthly_rate = calculate_monthly_rate(mortgage);

    monthly_payment = mortgage.principal * monthly_rate * pow(monthly_rate, mortgage.term_years * 12);

    return monthly_payment / pow(monthly_rate, mortgage.term_years * 12);
}