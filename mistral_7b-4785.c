//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define LOAN_TERM 360 // 30 years * 12 months
#define RATE_PER_MONTH 0.01
#define EPSILON 0.0001
#define PI 3.1415926535897932384626433832795

typedef struct {
    double principal;
    double annual_rate;
    double years;
} loan;

loan create_loan(double p, double r, double y) {
    loan l;
    l.principal = p;
    l.annual_rate = r;
    l.years = y;
    return l;
}

double factorial(int n) {
    double f = 1;
    for (int i = 1; i <= n; i++) {
        f *= i;
    }
    return f;
}

double calculate_mortgage_payment(loan l) {
    double r = l.annual_rate / 12.0;
    double p = l.principal;
    double n = l.years * 12;

    double m = p * r * pow(1 + r, n) / (pow(1 + r, n) - 1);

    return m;
}

int main(void) {
    srand(time(NULL));

    double principle = (double) rand() / RAND_MAX * 100000 + 10000;
    double rate = (double) rand() / RAND_MAX * 0.05 + 0.03;
    double years = (double) rand() / RAND_MAX * 30 + 15;

    loan my_loan = create_loan(principle, rate, years);

    double payment = calculate_mortgage_payment(my_loan);

    printf("Mortgage Payment: $%.2f\n", payment);

    return 0;
}