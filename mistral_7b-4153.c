//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MIN(x, y) ((x) < (y) ? (x) : (y))

typedef struct mortgage {
    double principal;
    double annual_interest_rate;
    int loan_term; // in months
    int payments;
} mortgage;

mortgage create_mortgage(double p, double r, int t) {
    mortgage m;
    m.principal = p;
    m.annual_interest_rate = r;
    m.loan_term = t;
    m.payments = 0;
    return m;
}

double monthly_interest_rate(mortgage m) {
    return pow(1.0 + m.annual_interest_rate / 100.0 / 12.0, -1.0);
}

int number_of_payments(mortgage m) {
    return m.loan_term * 12;
}

void calculate_mortgage(mortgage m) {
    m.payments = number_of_payments(m);

    double monthly_payment = m.principal * monthly_interest_rate(m) *
                             pow(monthly_interest_rate(m), m.payments);

    double total_paid = monthly_payment * m.payments;
    double total_interest = total_paid - m.principal;

    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Paid: $%.2f\n", total_paid);
    printf("Total Interest: $%.2f\n", total_interest);
}

int main(void) {
    mortgage my_mortgage = create_mortgage(300000.0, 4.5, 360);
    calculate_mortgage(my_mortgage);

    return EXIT_SUCCESS;
}