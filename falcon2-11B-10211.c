//Falcon2-11B DATASET v1.0 Category: Mortgage Calculator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    float rate;
    float term;
    float downpayment;
    float principal;
    float amortization;
    float interest;
    float total_paid;
} Mortgage;

void mortgage_init(Mortgage *mortgage) {
    mortgage->rate = 0.0;
    mortgage->term = 0.0;
    mortgage->downpayment = 0.0;
    mortgage->principal = 0.0;
    mortgage->amortization = 0.0;
    mortgage->interest = 0.0;
    mortgage->total_paid = 0.0;
}

void mortgage_destroy(Mortgage *mortgage) {
    mortgage_init(mortgage);
    free(mortgage);
}

float mortgage_payment(Mortgage *mortgage) {
    return (mortgage->principal * mortgage->rate) / (pow(1.0 + mortgage->rate, mortgage->term) - 1.0);
}

float mortgage_interest(Mortgage *mortgage) {
    return mortgage_payment(mortgage) * mortgage->term;
}

float mortgage_downpayment(Mortgage *mortgage) {
    return mortgage->principal - mortgage_interest(mortgage);
}

float mortgage_principal(Mortgage *mortgage) {
    return mortgage_downpayment(mortgage) / (1.0 - pow(1.0 + mortgage->rate, -mortgage->term));
}

int main() {
    Mortgage mortgage;
    mortgage_init(&mortgage);

    printf("Enter mortgage rate: ");
    scanf("%f", &mortgage.rate);

    printf("Enter mortgage term: ");
    scanf("%f", &mortgage.term);

    printf("Enter downpayment: ");
    scanf("%f", &mortgage.downpayment);

    printf("Enter principal: ");
    scanf("%f", &mortgage.principal);

    printf("Enter amortization: ");
    scanf("%f", &mortgage.amortization);

    printf("Enter interest: ");
    scanf("%f", &mortgage.interest);

    printf("Enter total paid: ");
    scanf("%f", &mortgage.total_paid);

    printf("Mortgage rate: %.2f\n", mortgage.rate);
    printf("Mortgage term: %.2f\n", mortgage.term);
    printf("Downpayment: %.2f\n", mortgage.downpayment);
    printf("Principal: %.2f\n", mortgage.principal);
    printf("Amortization: %.2f\n", mortgage.amortization);
    printf("Interest: %.2f\n", mortgage.interest);
    printf("Total paid: %.2f\n", mortgage.total_paid);

    printf("Monthly payment: %.2f\n", mortgage_payment(&mortgage));
    printf("Total interest: %.2f\n", mortgage_interest(&mortgage));
    printf("Downpayment: %.2f\n", mortgage_downpayment(&mortgage));
    printf("Principal: %.2f\n", mortgage_principal(&mortgage));

    mortgage_destroy(&mortgage);

    return 0;
}