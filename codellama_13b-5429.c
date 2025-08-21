//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: energetic
#include <stdio.h>

struct mortgage_calculator {
    double loan_amount;
    double interest_rate;
    int loan_term;
    int start_date;
    int end_date;
    double monthly_payment;
};

void calculate_mortgage(struct mortgage_calculator *mortgage) {
    double principal = mortgage->loan_amount;
    double interest = mortgage->interest_rate / 100;
    double interest_total = 0;
    int months = mortgage->loan_term;
    int month = mortgage->start_date;
    int year = mortgage->start_date;
    double monthly_payment = 0;

    while (month <= mortgage->end_date) {
        interest_total += (principal * interest);
        monthly_payment = (principal * interest) / months;
        principal -= monthly_payment;
        month++;
        if (month == 12) {
            month = 0;
            year++;
        }
    }

    mortgage->monthly_payment = monthly_payment;
}

int main() {
    struct mortgage_calculator mortgage;
    mortgage.loan_amount = 100000;
    mortgage.interest_rate = 4.5;
    mortgage.loan_term = 30;
    mortgage.start_date = 2022;
    mortgage.end_date = 2052;

    calculate_mortgage(&mortgage);

    printf("Mortgage Calculator\n");
    printf("Loan Amount: $%.2f\n", mortgage.loan_amount);
    printf("Interest Rate: %.2f%%\n", mortgage.interest_rate);
    printf("Loan Term: %d years\n", mortgage.loan_term);
    printf("Start Date: %d/%d\n", mortgage.start_date, mortgage.start_date + 1);
    printf("End Date: %d/%d\n", mortgage.end_date, mortgage.end_date + 1);
    printf("Monthly Payment: $%.2f\n", mortgage.monthly_payment);

    return 0;
}