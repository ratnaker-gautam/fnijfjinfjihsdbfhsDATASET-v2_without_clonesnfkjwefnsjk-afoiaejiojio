//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    char name[50];
    double balance;
    double interest_rate;
    int term_years;
    int term_months;
    double monthly_payment;
} mortgage;

void calculate_mortgage_payment(mortgage *m) {
    double r = (m->interest_rate / 100) / 12;
    int n = m->term_years * 12 + m->term_months;
    double pv = m->balance;
    double pmt = (r * pv) / (1 - pow(1 + r, -n));
    m->monthly_payment = round(pmt * 100) / 100;
}

int main() {
    int num_mortgages;
    printf("How many mortgages? ");
    scanf("%d", &num_mortgages);

    mortgage *mortgages = malloc(num_mortgages * sizeof(mortgage));

    for (int i = 0; i < num_mortgages; i++) {
        printf("Enter name for mortgage %d: ", i+1);
        scanf("%s", mortgages[i].name);

        printf("Enter balance for mortgage %s: ", mortgages[i].name);
        scanf("%lf", &mortgages[i].balance);

        printf("Enter interest rate for mortgage %s: ", mortgages[i].name);
        scanf("%lf", &mortgages[i].interest_rate);

        printf("Enter term (years) for mortgage %s: ", mortgages[i].name);
        scanf("%d", &mortgages[i].term_years);

        printf("Enter term (months) for mortgage %s: ", mortgages[i].name);
        scanf("%d", &mortgages[i].term_months);

        calculate_mortgage_payment(&mortgages[i]);
        printf("Monthly payment for mortgage %s: $%.2f\n", mortgages[i].name, mortgages[i].monthly_payment);
    }

    free(mortgages);

    return 0;
}