//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

struct Mortgage {
    char name[50];
    double principal;
    double rate;
    int term;
};

void input(struct Mortgage *m) {
    printf("Enter the name of the borrower: ");
    scanf("%s", m->name);
    printf("Enter the principal amount: $");
    scanf("%lf", &m->principal);
    printf("Enter the interest rate (in decimal): ");
    scanf("%lf", &m->rate);
    printf("Enter the term of the mortgage (in months): ");
    scanf("%d", &m->term);
}

double calculateMonthlyPayment(struct Mortgage *m) {
    double r = m->rate / 1200;
    double n = m->term * 12;
    double pv = m->principal;
    double pmt = pv * r / (1 - pow(1 + r, -n));
    return pmt;
}

double calculateTotalInterest(struct Mortgage *m) {
    double r = m->rate / 1200;
    double n = m->term * 12;
    double pv = m->principal;
    double pmt = pv * r / (1 - pow(1 + r, -n));
    double ti = m->principal * r * n - pmt * n;
    return ti;
}

void output(struct Mortgage *m) {
    printf("\nName of the borrower: %s\n", m->name);
    printf("Principal amount: $%.2lf\n", m->principal);
    printf("Interest rate: %.2lf%%\n", m->rate * 100);
    printf("Term of the mortgage: %d months\n", m->term);
    printf("Monthly payment: $%.2lf\n", calculateMonthlyPayment(m));
    printf("Total interest paid: $%.2lf\n", calculateTotalInterest(m));
}

int main() {
    struct Mortgage m;
    input(&m);
    output(&m);
    return 0;
}