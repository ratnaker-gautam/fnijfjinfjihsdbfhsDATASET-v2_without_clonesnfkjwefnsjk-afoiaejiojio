//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LEN 1024

struct mortgage {
    double principal;
    double annual_rate;
    int term;
    int payments;
    double monthly_payment;
    double total_payment;
    double total_interest;
};

void calculate_mortgage(struct mortgage *mortgage) {
    mortgage->monthly_payment = mortgage->principal * pow(1 + mortgage->annual_rate / 100 / 12, mortgage->term * 12) / (pow(1 + mortgage->annual_rate / 100 / 12, mortgage->term * 12) - 1);
    mortgage->total_payment = mortgage->monthly_payment * mortgage->payments;
    mortgage->total_interest = mortgage->total_payment - mortgage->principal;
}

void print_mortgage(struct mortgage mortgage) {
    printf("Principal: $%.2f\n", mortgage.principal);
    printf("Annual Interest Rate: %%.2f%%\n", mortgage.annual_rate);
    printf("Loan Term: %d years\n", mortgage.term);
    printf("Number of Payments: %d\n", mortgage.payments);
    printf("Monthly Payment: $%.2f\n", mortgage.monthly_payment);
    printf("Total Payment: $%.2f\n", mortgage.total_payment);
    printf("Total Interest: $%.2f\n", mortgage.total_interest);
}

int main() {
    char input_str[MAX_LEN];
    struct mortgage mortgage;
    int index;

    printf("Enter mortgage details in format: Principal AnnualInterestRate Term Payments\n");
    fgets(input_str, MAX_LEN, stdin);
    sscanf(input_str, "%lf %*s %d %d", &mortgage.principal, &mortgage.term, &mortgage.payments);
    mortgage.annual_rate = atof(strtok(input_str, " "));
    mortgage.annual_rate *= 12;

    calculate_mortgage(&mortgage);

    print_mortgage(mortgage);

    return 0;
}