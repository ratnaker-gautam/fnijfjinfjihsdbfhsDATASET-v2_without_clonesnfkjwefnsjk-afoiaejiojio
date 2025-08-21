//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double principal;
    double interest_rate;
    int term_years;
    int term_months;
    double monthly_payment;
    double total_payment;
    double total_interest;
} Mortgage;

Mortgage calculate_mortgage(double principal, double interest_rate, int term_years, int term_months) {
    int term_total_months = (term_years * 12) + term_months;
    double monthly_rate = interest_rate / (12 * 100);
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -term_total_months));
    double total_payment = monthly_payment * term_total_months;
    double total_interest = total_payment - principal;
    Mortgage mortgage = {principal, interest_rate, term_years, term_months, monthly_payment, total_payment, total_interest};
    return mortgage;
}

void print_mortgage(Mortgage mortgage) {
    printf("Principal: $%.2f\n", mortgage.principal);
    printf("Interest Rate: %.2f%%\n", mortgage.interest_rate * 100);
    printf("Term (years): %d\n", mortgage.term_years);
    printf("Term (months): %d\n", mortgage.term_months);
    printf("Monthly Payment: $%.2f\n", mortgage.monthly_payment);
    printf("Total Payment: $%.2f\n", mortgage.total_payment);
    printf("Total Interest: $%.2f\n", mortgage.total_interest);
    printf("\n");
}

int main(int argc, char *argv[]) {
    double principal;
    double interest_rate;
    int term_years;
    int term_months;
    Mortgage mortgage;

    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter term (years): ");
    scanf("%d", &term_years);

    printf("Enter term (months): ");
    scanf("%d", &term_months);

    mortgage = calculate_mortgage(principal, interest_rate, term_years, term_months);
    print_mortgage(mortgage);

    return 0;
}