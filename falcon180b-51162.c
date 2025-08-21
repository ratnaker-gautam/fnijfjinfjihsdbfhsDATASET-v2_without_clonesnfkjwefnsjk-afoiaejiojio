//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MONTHS_PER_YEAR 12
#define PI 3.14159265358979323846

typedef struct {
    double principal;
    double interest_rate;
    double term_in_months;
    double monthly_payment;
    double total_interest;
    double total_cost;
} Mortgage;

Mortgage* new_mortgage(double principal, double interest_rate, int term_in_months) {
    Mortgage* mortgage = (Mortgage*) malloc(sizeof(Mortgage));
    mortgage->principal = principal;
    mortgage->interest_rate = interest_rate;
    mortgage->term_in_months = term_in_months;
    mortgage->monthly_payment = (principal * interest_rate / (1 - pow(1 + interest_rate, -term_in_months))) / MONTHS_PER_YEAR;
    mortgage->total_interest = mortgage->monthly_payment * term_in_months - principal;
    mortgage->total_cost = mortgage->total_interest + principal;
    return mortgage;
}

void print_mortgage(Mortgage* mortgage) {
    printf("Principal: $%.2f\n", mortgage->principal);
    printf("Interest rate: %.2f%%\n", mortgage->interest_rate * 100);
    printf("Term (months): %d\n", mortgage->term_in_months);
    printf("Monthly payment: $%.2f\n", mortgage->monthly_payment);
    printf("Total interest: $%.2f\n", mortgage->total_interest);
    printf("Total cost: $%.2f\n", mortgage->total_cost);
}

int main() {
    double principal;
    double interest_rate;
    int term_in_months;

    printf("Enter principal amount: $");
    scanf("%lf", &principal);

    printf("Enter interest rate (in percentage): ");
    scanf("%lf", &interest_rate);

    printf("Enter term (in months): ");
    scanf("%d", &term_in_months);

    Mortgage* mortgage = new_mortgage(principal, interest_rate, term_in_months);
    print_mortgage(mortgage);

    free(mortgage);
    return 0;
}