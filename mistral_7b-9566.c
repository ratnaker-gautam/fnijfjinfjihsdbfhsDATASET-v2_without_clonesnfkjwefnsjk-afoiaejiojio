//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct { float principal, interest_rate, years, monthly_payment; } mortgage;

void mortgage_init(mortgage *m, float p, float r, float t) {
    m->principal = p;
    m->interest_rate = r;
    m->years = t;
}

float mortgage_monthly_payment(mortgage m) {
    float p = m.principal, r = m.interest_rate / 12.0, t = m.years * 12;
    return p * r / (1 - pow(1 + r, -t));
}

void print_mortgage(const mortgage *m) {
    printf("MORTGAGE CALCULATOR:\n");
    printf("Principal: $%.2f\n", m->principal);
    printf("Interest Rate: %.2f%%\n", m->interest_rate);
    printf("Term (Years): %.1f\n", m->years);
    printf("Monthly Payment: $%.2f\n", m->monthly_payment);
}

int main() {
    mortgage my_mortgage;
    char str[100];

    printf("Enter principal: ");
    fgets(str, sizeof(str), stdin);
    sscanf(str, "%f", &my_mortgage.principal);

    printf("Enter interest rate (as percentage): ");
    fgets(str, sizeof(str), stdin);
    sscanf(str, "%f%*s", &my_mortgage.interest_rate);

    printf("Enter term (in years): ");
    fgets(str, sizeof(str), stdin);
    sscanf(str, "%f", &my_mortgage.years);

    mortgage_init(&my_mortgage, my_mortgage.principal, my_mortgage.interest_rate, my_mortgage.years);
    print_mortgage(&my_mortgage);

    printf("Monthly Payment: $%.2f\n", mortgage_monthly_payment(my_mortgage));

    return 0;
}