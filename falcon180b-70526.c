//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_TERM 30

struct mortgage {
    double principal;
    double interest_rate;
    int term;
};

void print_mortgage(struct mortgage *mortgage) {
    printf("Principal: $%.2f\n", mortgage->principal);
    printf("Interest Rate: %.2f%%\n", mortgage->interest_rate * 100);
    printf("Term: %d years\n", mortgage->term);
}

double calculate_monthly_payment(struct mortgage *mortgage) {
    double monthly_interest_rate = mortgage->interest_rate / 1200;
    double monthly_payment = (mortgage->principal * monthly_interest_rate) /
                            (1 - pow(1 + monthly_interest_rate, -mortgage->term * 12));
    return monthly_payment;
}

double calculate_total_interest(struct mortgage *mortgage) {
    double monthly_payment = calculate_monthly_payment(mortgage);
    double total_interest = (monthly_payment * mortgage->term * 12) - mortgage->principal;
    return total_interest;
}

int main() {
    struct mortgage mortgage;
    printf("Enter principal amount: ");
    scanf("%lf", &mortgage.principal);
    printf("Enter interest rate: ");
    scanf("%lf", &mortgage.interest_rate);
    printf("Enter term in years: ");
    scanf("%d", &mortgage.term);

    if (mortgage.term > MAX_TERM) {
        printf("Error: Term cannot be more than %d years.\n", MAX_TERM);
        return 1;
    }

    printf("Monthly Payment: $%.2f\n", calculate_monthly_payment(&mortgage));
    printf("Total Interest: $%.2f\n", calculate_total_interest(&mortgage));

    print_mortgage(&mortgage);

    return 0;
}