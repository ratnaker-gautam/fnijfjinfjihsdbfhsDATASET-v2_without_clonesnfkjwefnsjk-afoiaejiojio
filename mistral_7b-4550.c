//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: realistic
#include <stdio.h>
#include <math.h>

#define MONTHS_PER_YEAR 12

typedef struct {
    double principal;
    double annual_interest_rate;
    int num_payments;
} mortgage;

void print_mortgage_info(mortgage mortgage);
mortgage get_user_input();
double calculate_monthly_payment(mortgage mortgage);

int main() {
    mortgage user_input = get_user_input();
    double monthly_payment = calculate_monthly_payment(user_input);

    printf("\nMonthly Mortgage Payment:\n");
    print_mortgage_info(user_input);
    printf("$%.2f\n", monthly_payment);

    return 0;
}

mortgage get_user_input() {
    mortgage user_input;

    printf("Enter loan principal: $");
    scanf("%lf", &user_input.principal);

    printf("Enter annual interest rate (%):");
    scanf("%d", &user_input.annual_interest_rate);
    user_input.annual_interest_rate /= 100.0;

    printf("Enter loan term (years):");
    scanf("%d", &user_input.num_payments);
    user_input.num_payments *= MONTHS_PER_YEAR;

    return user_input;
}

double calculate_monthly_payment(mortgage mortgage) {
    double monthly_interest_rate = mortgage.annual_interest_rate / MONTHS_PER_YEAR;
    double loan_term_in_months = mortgage.num_payments;

    double monthly_payment =
        pow(1 + monthly_interest_rate, loan_term_in_months) * mortgage.principal * monthly_interest_rate / (pow(1 + monthly_interest_rate, loan_term_in_months) - 1);

    return monthly_payment;
}

void print_mortgage_info(mortgage mortgage) {
    printf("\nPrincipal: $%.2f\n", mortgage.principal);
    printf("Annual Interest Rate: %.2f%%\n", mortgage.annual_interest_rate * 100.0);
    printf("Loan Term: %d years (%d months)\n", mortgage.num_payments / MONTHS_PER_YEAR, mortgage.num_payments);
}