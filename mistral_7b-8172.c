//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct mortgage {
    double principal;
    double annual_interest_rate;
    int number_of_payments;
} mortgage;

double calculate_mortgage_payment(mortgage mortgage) {
    double monthly_rate = mortgage.annual_interest_rate / 12.0;
    double n = mortgage.number_of_payments;
    double pv = mortgage.principal;
    double r = monthly_rate;
    double num_payments = n;
    double pmt;

    pmt = pv * r * pow((1 + r), num_payments) / (pow((1 + r), num_payments) - 1);

    return pmt;
}

mortgage parse_mortgage_input(char *line) {
    mortgage mortgage;
    char *token;
    int i = 0;

    token = strtok(line, " ");
    mortgage.principal = atof(token);

    token = strtok(NULL, " ");
    mortgage.annual_interest_rate = atof(token);

    token = strtok(NULL, " ");
    mortgage.number_of_payments = atoi(token);

    return mortgage;
}

int main() {
    FILE *file;
    char line[1024];
    mortgage mortgage;
    double monthly_payment;

    file = fopen("mortgages.txt", "r");

    while (fgets(line, sizeof(line), file) != NULL) {
        mortgage = parse_mortgage_input(line);
        monthly_payment = calculate_mortgage_payment(mortgage);
        printf("Mortgage with principal %lf, annual interest rate %lf, and %d payments has monthly payment of %lf.\n", mortgage.principal, mortgage.annual_interest_rate, mortgage.number_of_payments, monthly_payment);
    }

    fclose(file);
    return 0;
}