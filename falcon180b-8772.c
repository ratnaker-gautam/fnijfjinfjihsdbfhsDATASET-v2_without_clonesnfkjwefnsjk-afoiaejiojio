//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LEN 100

struct mortgage {
    char name[MAX_LEN];
    double principal;
    double rate;
    int term;
};

void read_mortgage(struct mortgage *m) {
    printf("Enter mortgage name: ");
    scanf("%s", m->name);

    printf("Enter principal amount: ");
    scanf("%lf", &m->principal);

    printf("Enter interest rate: ");
    scanf("%lf", &m->rate);

    printf("Enter term in years: ");
    scanf("%d", &m->term);
}

double calculate_payment(struct mortgage *m) {
    double payment;
    double interest_rate_monthly = m->rate / 1200;
    double num_payments = m->term * 12;
    double pv = m->principal;

    payment = (pv * interest_rate_monthly) / (1 - pow(1 + interest_rate_monthly, -num_payments));

    return payment;
}

void print_mortgage(struct mortgage *m) {
    printf("Mortgage name: %s\n", m->name);
    printf("Principal amount: $%.2lf\n", m->principal);
    printf("Interest rate: %.2lf%%\n", m->rate * 100);
    printf("Term: %d years\n", m->term);
    printf("Monthly payment: $%.2lf\n", calculate_payment(m));
}

void main() {
    struct mortgage m;
    int num_mortgages;

    printf("Enter number of mortgages: ");
    scanf("%d", &num_mortgages);

    for (int i = 0; i < num_mortgages; i++) {
        read_mortgage(&m);
        print_mortgage(&m);
    }
}