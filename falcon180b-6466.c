//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

struct Mortgage {
    int principal;
    int interest_rate;
    int term;
    int monthly_payment;
    int total_interest;
    int total_payment;
};

// Function to calculate monthly payment
void calculate_monthly_payment(struct Mortgage *mortgage) {
    int rate_per_month = mortgage->interest_rate / 1200;
    int term_in_months = mortgage->term * 12;
    int monthly_interest = rate_per_month * mortgage->principal / (1 - pow(1 + rate_per_month, -term_in_months));
    mortgage->monthly_payment = (mortgage->principal * monthly_interest) / (1 - pow(1 + monthly_interest, -term_in_months));
}

// Function to calculate total interest
void calculate_total_interest(struct Mortgage *mortgage) {
    int rate_per_month = mortgage->interest_rate / 1200;
    int term_in_months = mortgage->term * 12;
    int monthly_interest = rate_per_month * mortgage->principal / (1 - pow(1 + rate_per_month, -term_in_months));
    int total_interest = (monthly_interest * term_in_months) - mortgage->principal;
    mortgage->total_interest = total_interest;
}

// Function to calculate total payment
void calculate_total_payment(struct Mortgage *mortgage) {
    int total_payment = mortgage->monthly_payment * mortgage->term * 12;
    mortgage->total_payment = total_payment;
}

int main() {
    struct Mortgage mortgage;
    printf("Enter principal amount: ");
    scanf("%d", &mortgage.principal);
    printf("Enter interest rate: ");
    scanf("%d", &mortgage.interest_rate);
    printf("Enter term in years: ");
    scanf("%d", &mortgage.term);

    calculate_monthly_payment(&mortgage);
    calculate_total_interest(&mortgage);
    calculate_total_payment(&mortgage);

    printf("\nMonthly Payment: $%d\n", mortgage.monthly_payment);
    printf("Total Interest: $%d\n", mortgage.total_interest);
    printf("Total Payment: $%d\n", mortgage.total_payment);

    return 0;
}