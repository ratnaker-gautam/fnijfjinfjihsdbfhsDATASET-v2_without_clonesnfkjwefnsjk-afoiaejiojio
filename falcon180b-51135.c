//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define MONTHS_PER_YEAR 12
#define TERM_YEARS 30

typedef struct {
    double principal;
    double interest_rate;
    double monthly_payment;
    int num_months;
} Mortgage;

Mortgage calculate_mortgage(double principal, double interest_rate) {
    double monthly_interest_rate = interest_rate / 100.0 / MONTHS_PER_YEAR;
    double monthly_payment = principal * monthly_interest_rate * pow(1 + monthly_interest_rate, TERM_YEARS) / (pow(1 + monthly_interest_rate, TERM_YEARS) - 1);
    int num_months = TERM_YEARS * MONTHS_PER_YEAR;

    Mortgage mortgage = {
       .principal = principal,
       .interest_rate = interest_rate,
       .monthly_payment = monthly_payment,
       .num_months = num_months
    };

    return mortgage;
}

void display_mortgage_summary(Mortgage mortgage) {
    printf("Principal: $%.2f\n", mortgage.principal);
    printf("Interest Rate: %.2f%%\n", mortgage.interest_rate * 100.0);
    printf("Monthly Payment: $%.2f\n", mortgage.monthly_payment);
    printf("Term: %d months\n", mortgage.num_months);
}

int main() {
    double principal, interest_rate;

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &interest_rate);

    Mortgage mortgage = calculate_mortgage(principal, interest_rate);

    display_mortgage_summary(mortgage);

    return 0;
}