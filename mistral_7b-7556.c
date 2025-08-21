//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LENGTH 100
#define MONTHS_IN_YEAR 12

typedef struct {
    double principal;
    double annual_interest_rate;
    int number_of_payments;
} mortgage;

void print_mortgage(mortgage m) {
    double monthly_interest_rate = m.annual_interest_rate / MONTHS_IN_YEAR;
    double monthly_payment = pow(1 + monthly_interest_rate, m.number_of_payments) * m.annual_interest_rate * m.principal / (pow(1 + monthly_interest_rate, m.number_of_payments) - 1);

    printf("Principal: $%.2f\n", m.principal);
    printf("Annual interest rate: %%.2f%%\n", m.annual_interest_rate);
    printf("Number of payments: %d\n", m.number_of_payments);
    printf("Monthly payment: $%.2f\n", monthly_payment);
}

int parse_arguments(int argc, char* argv[], mortgage* m) {
    if (argc != 4) {
        printf("Usage: %s <principal> <annual_interest_rate> <number_of_payments>\n", argv[0]);
        return -1;
    }

    m->principal = atof(argv[1]);
    m->annual_interest_rate = atof(argv[2]) / 100.0;
    m->number_of_payments = atoi(argv[3]);

    if (m->principal <= 0 || m->annual_interest_rate <= 0 || m->number_of_payments <= 0) {
        printf("Invalid arguments. Principal, annual interest rate and number of payments must be positive numbers.\n");
        return -1;
    }

    return 0;
}

int main(int argc, char* argv[]) {
    mortgage m;
    int result = parse_arguments(argc, argv, &m);
    if (result == -1) {
        return result;
    }

    print_mortgage(m);

    return 0;
}