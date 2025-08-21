//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STRING_LENGTH 100
#define MAX_AMORTIZATION_PERIODS 30

struct Mortgage {
    char property_name[MAX_STRING_LENGTH];
    double loan_amount;
    double interest_rate;
    int amortization_period;
};

void print_mortgage(struct Mortgage mortgage) {
    printf("Property Name: %s\n", mortgage.property_name);
    printf("Loan Amount: $%.2f\n", mortgage.loan_amount);
    printf("Interest Rate: %.2f%%\n", mortgage.interest_rate * 100);
    printf("Amortization Period: %d years\n", mortgage.amortization_period);
}

void calculate_mortgage_payment(struct Mortgage mortgage, double down_payment, double *monthly_payment) {
    double loan_amount = mortgage.loan_amount - down_payment;
    double monthly_interest_rate = mortgage.interest_rate / 12;
    double num_periods = mortgage.amortization_period * 12;

    *monthly_payment = loan_amount * monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -num_periods));
}

int main() {
    struct Mortgage mortgage;
    double down_payment, monthly_payment;

    printf("Enter property name: ");
    scanf("%s", mortgage.property_name);

    printf("Enter loan amount: ");
    scanf("%lf", &mortgage.loan_amount);

    printf("Enter interest rate: ");
    scanf("%lf", &mortgage.interest_rate);

    printf("Enter amortization period: ");
    scanf("%d", &mortgage.amortization_period);

    printf("Enter down payment: ");
    scanf("%lf", &down_payment);

    calculate_mortgage_payment(mortgage, down_payment, &monthly_payment);

    print_mortgage(mortgage);
    printf("Monthly Payment: $%.2f\n", monthly_payment);

    return 0;
}