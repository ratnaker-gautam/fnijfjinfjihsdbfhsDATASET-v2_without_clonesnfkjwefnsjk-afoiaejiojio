//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#define MAX_LEN 100

typedef struct {
    float principal;
    float interest_rate;
    int term_years;
    int term_months;
    float monthly_payment;
} mortgage;

void calculate_mortgage(mortgage *m) {
    float monthly_interest_rate = m->interest_rate / 12.0;
    float term_months = m->term_years * 12 + m->term_months;
    m->monthly_payment = (m->principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -term_months));
}

void print_mortgage(mortgage m) {
    printf("Principal: %.2f\n", m.principal);
    printf("Interest rate: %.2f%%\n", m.interest_rate);
    printf("Term (years): %d\n", m.term_years);
    printf("Term (months): %d\n", m.term_months);
    printf("Monthly payment: %.2f\n", m.monthly_payment);
}

int main(void) {
    mortgage my_mortgage;
    char input[MAX_LEN];

    printf("Enter mortgage principal: ");
    fgets(input, MAX_LEN, stdin);
    sscanf(input, "%f", &my_mortgage.principal);

    printf("Enter interest rate (e.g., 0.05 for 5%): ");
    fgets(input, MAX_LEN, stdin);
    sscanf(input, "%f", &my_mortgage.interest_rate);

    printf("Enter term in years: ");
    fgets(input, MAX_LEN, stdin);
    sscanf(input, "%d", &my_mortgage.term_years);

    printf("Enter term in months (optional): ");
    fgets(input, MAX_LEN, stdin);
    sscanf(input, "%d", &my_mortgage.term_months);

    calculate_mortgage(&my_mortgage);
    print_mortgage(my_mortgage);

    return 0;
}