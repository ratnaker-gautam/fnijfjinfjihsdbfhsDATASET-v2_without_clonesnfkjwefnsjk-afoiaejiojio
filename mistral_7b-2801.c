//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct {
    double principal;
    double annual_rate;
    int term_years;
} mortgage_t;

double calculate_monthly_payment(mortgage_t mortgage);

int main() {
    mortgage_t mortgage;
    double monthly_payment;

    printf("Enter loan amount: ");
    scanf("%lf", &mortgage.principal);
    printf("Enter annual interest rate (as a decimal): ");
    scanf("%lf", &mortgage.annual_rate);
    printf("Enter loan term in years: ");
    scanf("%d", &mortgage.term_years);

    mortgage.annual_rate /= 100.0;
    mortgage.term_years *= 12;

    monthly_payment = calculate_monthly_payment(mortgage);

    printf("Monthly mortgage payment: $%.2f\n", monthly_payment);

    return 0;
}

double calculate_monthly_payment(mortgage_t mortgage) {
    double monthly_interest_rate, monthly_payment, temp_payment;

    if (mortgage.term_years == 0) {
        return mortgage.principal * mortgage.annual_rate;
    }

    monthly_interest_rate = mortgage.annual_rate / 12.0;

    temp_payment = mortgage.principal * monthly_interest_rate * pow(1 + monthly_interest_rate, mortgage.term_years);

    monthly_payment = temp_payment / (pow(1 + monthly_interest_rate, mortgage.term_years) - 1);

    return MIN(temp_payment, mortgage.principal * monthly_interest_rate) - (mortgage.principal * monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -mortgage.term_years)));
}