//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define PI 3.14159265358979323846
#define BASE 10
#define LOG_BASE_E 2.71828182845904510820

typedef struct {
    double principal;
    double interest_rate;
    int term;
} mortgage;

void calculate_mortgage(mortgage *m) {
    double monthly_rate, monthly_payment, total_payment;

    monthly_rate = (m->interest_rate / 12) / BASE;
    monthly_payment = pow(1 + (monthly_rate), m->term) * m->principal / pow(1 + monthly_rate, m->term);
    total_payment = monthly_payment * m->term;

    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Payment: $%.2f\n", total_payment);
}

int main(int argc, char **argv) {
    mortgage my_mortgage;
    char *token;
    int term;
    double principal, interest_rate;

    if (argc != 4) {
        printf("Usage: %s <principal> <interest_rate> <term>\n", argv[0]);
        exit(1);
    }

    principal = atof(argv[1]);
    interest_rate = atof(argv[2]);
    term = atoi(argv[3]);

    my_mortgage.principal = principal;
    my_mortgage.interest_rate = interest_rate;
    my_mortgage.term = term;

    calculate_mortgage(&my_mortgage);

    return 0;
}