//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

#define MAX_BUFFER_SIZE 1024

typedef struct {
    double principal;
    double interest_rate;
    int term;
} mortgage_t;

void get_mortgage_details(mortgage_t *mortgage) {
    char input_buffer[MAX_BUFFER_SIZE];
    printf("Enter the principal amount: ");
    fgets(input_buffer, MAX_BUFFER_SIZE, stdin);
    sscanf(input_buffer, "%lf", &mortgage->principal);

    printf("Enter the interest rate: ");
    fgets(input_buffer, MAX_BUFFER_SIZE, stdin);
    sscanf(input_buffer, "%lf", &mortgage->interest_rate);

    printf("Enter the term in years: ");
    fgets(input_buffer, MAX_BUFFER_SIZE, stdin);
    sscanf(input_buffer, "%d", &mortgage->term);
}

void calculate_monthly_payment(mortgage_t *mortgage, double *monthly_payment) {
    double interest_rate_per_month = mortgage->interest_rate / 1200;
    double term_in_months = mortgage->term * 12;

    *monthly_payment = (mortgage->principal * interest_rate_per_month) /
        (1 - pow(1 + interest_rate_per_month, -term_in_months));
}

void print_mortgage_details(mortgage_t *mortgage, double monthly_payment) {
    printf("Principal amount: $%.2f\n", mortgage->principal);
    printf("Interest rate: %.2f%%\n", mortgage->interest_rate * 100);
    printf("Term: %d years\n", mortgage->term);
    printf("Monthly payment: $%.2f\n", monthly_payment);
}

int main() {
    mortgage_t mortgage;
    double monthly_payment;

    get_mortgage_details(&mortgage);
    calculate_monthly_payment(&mortgage, &monthly_payment);
    print_mortgage_details(&mortgage, monthly_payment);

    return 0;
}