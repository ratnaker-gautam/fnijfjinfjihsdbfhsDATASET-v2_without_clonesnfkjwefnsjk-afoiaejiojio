//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MIN_PRINCIPAL 10000
#define MAX_PRINCIPAL 1000000
#define MIN_INTEREST 1.0
#define MAX_INTEREST 20.0
#define MIN_TERM 5
#define MAX_TERM 30

typedef struct {
    double principal;
    double interest_rate;
    int term;
} Mortgage;

Mortgage get_mortgage_details() {
    Mortgage mortgage;
    int check_input;

    do {
        printf("Enter loan amount (min %d, max %d): ", MIN_PRINCIPAL, MAX_PRINCIPAL);
        scanf("%lf", &mortgage.principal);

        if (mortgage.principal < MIN_PRINCIPAL || mortgage.principal > MAX_PRINCIPAL) {
            printf("Invalid principal. Please enter a value between %d and %d.\n", MIN_PRINCIPAL, MAX_PRINCIPAL);
        }

    } while (mortgage.principal < MIN_PRINCIPAL || mortgage.principal > MAX_PRINCIPAL);

    do {
        printf("Enter annual interest rate (min %%.2f, max %%.2f): ", MIN_INTEREST * 0.01, MAX_INTEREST * 0.01);
        scanf("%lf", &mortgage.interest_rate);

        if (mortgage.interest_rate < MIN_INTEREST * 0.01 || mortgage.interest_rate > MAX_INTEREST * 0.01) {
            printf("Invalid interest rate. Please enter a value between %%.2f%% and %%.2f%%.\n", MIN_INTEREST, MAX_INTEREST);
        }

    } while (mortgage.interest_rate < MIN_INTEREST * 0.01 || mortgage.interest_rate > MAX_INTEREST * 0.01);

    do {
        printf("Enter loan term (min %d, max %d): ", MIN_TERM, MAX_TERM);
        scanf("%d", &mortgage.term);

        if (mortgage.term < MIN_TERM || mortgage.term > MAX_TERM) {
            printf("Invalid loan term. Please enter a value between %d and %d.\n", MIN_TERM, MAX_TERM);
        }

    } while (mortgage.term < MIN_TERM || mortgage.term > MAX_TERM);

    mortgage.interest_rate /= 100.0; // Convert annual interest rate to decimal

    double monthly_interest_rate = mortgage.interest_rate / 12.0;

    mortgage.principal *= pow(1 + monthly_interest_rate, mortgage.term * 12);

    double monthly_payment = mortgage.principal * monthly_interest_rate * (1 + monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, mortgage.term * 12));

    printf("Monthly payment: %.2f\n", monthly_payment);

    return mortgage;
}

int main() {
    Mortgage mortgage = get_mortgage_details();

    return 0;
}