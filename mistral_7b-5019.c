//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MONTHS_PER_YEAR 12

typedef struct {
    double principal;
    double annual_rate;
    int term_years;
    int term_months;
} mortgage_params;

void validate_mortgage_params(mortgage_params *params) {
    if (params->term_years < 1 || params->term_months < 0) {
        fprintf(stderr, "Invalid term length, please provide valid years and months.\n");
        exit(EXIT_FAILURE);
    }

    if (params->annual_rate <= 0) {
        fprintf(stderr, "Invalid annual interest rate, please provide a positive value.\n");
        exit(EXIT_FAILURE);
    }

    if (params->principal <= 0) {
        fprintf(stderr, "Invalid mortgage principal, please provide a positive value.\n");
        exit(EXIT_FAILURE);
    }
}

double monthly_interest_rate(double annual_rate) {
    return pow(1.0 + annual_rate / MONTHS_PER_YEAR, -1.0);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <principal> <annual_rate> <term_years> [<term_months>]\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    mortgage_params params = {
        .principal = atof(argv[1]),
        .annual_rate = atof(argv[2]) / 100.0,
        .term_years = atoi(argv[3]),
    };

    if (argc == 5) {
        params.term_months = atoi(argv[4]);
    }

    validate_mortgage_params(&params);

    double monthly_interest = monthly_interest_rate(params.annual_rate);

    int term_months = params.term_years * MONTHS_PER_YEAR + params.term_months;

    double monthly_payment = params.principal * monthly_interest * pow(1 + monthly_interest, term_months);

    printf("Monthly payment: $%.2f\n", monthly_payment);

    return EXIT_SUCCESS;
}