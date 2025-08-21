//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_TERM_YEARS 30
#define MAX_LOAN_AMOUNT 1000000

struct loan_t {
    double amount;
    double interest_rate;
    int term_years;
};

double calculate_monthly_payment(struct loan_t loan) {
    double monthly_rate = loan.interest_rate / 1200;
    int term_months = loan.term_years * 12;
    double pv = loan.amount;
    double pmt = (pv * monthly_rate) / (1 - pow(1 + monthly_rate, -term_months));
    return pmt;
}

double calculate_total_interest(struct loan_t loan) {
    double monthly_rate = loan.interest_rate / 1200;
    int term_months = loan.term_years * 12;
    double pv = loan.amount;
    double pmt = (pv * monthly_rate) / (1 - pow(1 + monthly_rate, -term_months));
    double total_pmt = pmt * term_months;
    return total_pmt - pv;
}

int main() {
    struct loan_t loan;

    printf("Enter loan amount: ");
    scanf("%lf", &loan.amount);

    printf("Enter interest rate: ");
    scanf("%lf", &loan.interest_rate);

    printf("Enter term in years: ");
    scanf("%d", &loan.term_years);

    if (loan.term_years > MAX_TERM_YEARS) {
        printf("Term cannot be greater than %d years.\n", MAX_TERM_YEARS);
        return 1;
    }

    if (loan.amount > MAX_LOAN_AMOUNT) {
        printf("Loan amount cannot be greater than %d.\n", MAX_LOAN_AMOUNT);
        return 1;
    }

    double monthly_payment = calculate_monthly_payment(loan);
    double total_interest = calculate_total_interest(loan);

    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Interest: $%.2f\n", total_interest);

    return 0;
}