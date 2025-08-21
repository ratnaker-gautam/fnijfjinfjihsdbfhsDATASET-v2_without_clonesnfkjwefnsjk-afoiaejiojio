//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LEN 100

struct mortgage {
    double principal;
    double annual_rate;
    int num_payments;
    double monthly_payment;
    double total_paid;
    char status[MAX_LEN];
};

void calculate_mortgage(struct mortgage *mortgage) {
    mortgage->monthly_payment = mortgage->principal * pow(1 + mortgage->annual_rate / 100.0 / 12.0, -mortgage->num_payments) / (pow(1 + mortgage->annual_rate / 100.0 / 12.0, -mortgage->num_payments) - 1);
    mortgage->total_paid = mortgage->monthly_payment * mortgage->num_payments;
    strcpy(mortgage->status, "Active");

    if (mortgage->num_payments <= 0) {
        printf("Error: Number of payments must be positive.\n");
        exit(EXIT_FAILURE);
    }

    if (mortgage->annual_rate <= 0) {
        printf("Error: Annual interest rate must be positive.\n");
        exit(EXIT_FAILURE);
    }

    if (mortgage->principal <= 0) {
        printf("Error: Principal amount must be positive.\n");
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s <principal> <annual_rate_percentage> <number_of_payments>\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct mortgage mortgage;
    mortgage.principal = atof(argv[1]);
    mortgage.annual_rate = atof(argv[2]);
    mortgage.num_payments = atoi(argv[3]);

    calculate_mortgage(&mortgage);

    printf("Principal: %.2f\n", mortgage.principal);
    printf("Annual interest rate: %.2f%%\n", mortgage.annual_rate);
    printf("Number of payments: %d\n", mortgage.num_payments);
    printf("Monthly payment: %.2f\n", mortgage.monthly_payment);
    printf("Total paid: %.2f\n", mortgage.total_paid);
    printf("Mortgage status: %s\n", mortgage.status);

    return EXIT_SUCCESS;
}