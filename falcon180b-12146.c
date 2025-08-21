//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: decentralized
#include <stdio.h>
#include <math.h>

#define MONTHS_PER_YEAR 12
#define MAX_YEARS 30
#define MAX_MONTHS (MAX_YEARS * MONTHS_PER_YEAR)
#define MAX_RATE 100
#define MAX_AMOUNT 1000000
#define MAX_TERM 100

typedef struct {
    int years;
    int months;
    double rate;
    double amount;
    double payment;
} Mortgage;

Mortgage mortgage_create(int years, int months, double rate, double amount) {
    Mortgage m = {
       .years = years,
       .months = months,
       .rate = rate,
       .amount = amount,
       .payment = 0.0
    };
    return m;
}

void mortgage_calculate(Mortgage *m) {
    double term = (double)m->years * MONTHS_PER_YEAR + m->months;
    double rate_monthly = m->rate / 1200.0;
    double payment_monthly = (m->amount * rate_monthly) / (1 - pow(1 + rate_monthly, -term));
    m->payment = payment_monthly;
}

void mortgage_print(Mortgage m) {
    printf("Years: %d\n", m.years);
    printf("Months: %d\n", m.months);
    printf("Rate: %.2f%%\n", m.rate / 100.0);
    printf("Amount: $%.2f\n", m.amount);
    printf("Payment: $%.2f\n", m.payment);
}

int main() {
    Mortgage m = mortgage_create(15, 0, 4.5, 200000);
    mortgage_calculate(&m);
    mortgage_print(m);
    return 0;
}