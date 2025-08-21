//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    double principal;
    double annual_interest_rate;
    int loan_term_years;
    int number_of_payments;
    double monthly_payment;
    double total_amount_paid;
    double total_interest_paid;
} mortgage;

void error_message(char *message) {
    printf("%s\n", message);
    exit(EXIT_FAILURE);
}

void validate_input(mortgage *m) {
    if (m->principal <= 0) {
        error_message("Invalid principal loan amount.");
    }

    if (m->annual_interest_rate <= 0) {
        error_message("Invalid annual interest rate.");
    }

    if (m->loan_term_years <= 0) {
        error_message("Invalid loan term (years).");
    }
}

void calculate_mortgage_details(mortgage *m) {
    validate_input(m);

    m->number_of_payments = m->loan_term_years * 12;
    m->monthly_payment = m->principal * pow(1 + m->annual_interest_rate / 100 / 12, m->number_of_payments) / (pow(1 + m->annual_interest_rate / 100 / 12, m->number_of_payments) - 1);

    m->total_amount_paid = m->number_of_payments * m->monthly_payment;
    m->total_interest_paid = m->total_amount_paid - m->principal;
}

int main() {
    mortgage my_mortgage;

    printf("Enter principal loan amount: ");
    scanf("%lf", &my_mortgage.principal);

    printf("Enter annual interest rate (as a percentage): ");
    scanf("%lf", &my_mortgage.annual_interest_rate);

    printf("Enter loan term (in years): ");
    scanf("%d", &my_mortgage.loan_term_years);

    calculate_mortgage_details(&my_mortgage);

    printf("\nMortgage Details:\n");
    printf("Number of Payments: %d\n", my_mortgage.number_of_payments);
    printf("Monthly Payment: $%.2f\n", my_mortgage.monthly_payment);
    printf("Total Amount Paid: $%.2f\n", my_mortgage.total_amount_paid);
    printf("Total Interest Paid: $%.2f\n", my_mortgage.total_interest_paid);

    return 0;
}