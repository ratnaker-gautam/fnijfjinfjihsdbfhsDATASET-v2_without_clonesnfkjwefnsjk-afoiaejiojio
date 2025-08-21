//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_MONTHLY_PAYMENT 10000
#define MAX_LOAN_AMOUNT 1000000
#define MAX_INTEREST_RATE 20.0

struct loan {
    double loan_amount;
    double interest_rate;
    int term_months;
    double monthly_payment;
};

void calculate_monthly_payment(struct loan* loan) {
    double interest_rate_monthly = loan->interest_rate / 12.0;
    double term_months_double = loan->term_months * 12.0;
    double denominator = pow(1 + interest_rate_monthly, term_months_double) - 1;
    loan->monthly_payment = loan->loan_amount * interest_rate_monthly / (denominator * 12.0);
}

void print_loan_summary(struct loan* loan) {
    printf("Loan Amount: $%.2f\n", loan->loan_amount);
    printf("Interest Rate: %.2f%%\n", loan->interest_rate * 100.0);
    printf("Term: %d months\n", loan->term_months);
    printf("Monthly Payment: $%.2f\n", loan->monthly_payment);
}

int main() {
    struct loan loan;
    double loan_amount, interest_rate, term_months;

    printf("Welcome to the Mortgage Calculator!\n");

    printf("Enter the loan amount (up to $%d): ", MAX_LOAN_AMOUNT);
    scanf("%lf", &loan_amount);

    if (loan_amount <= 0 || loan_amount > MAX_LOAN_AMOUNT) {
        printf("Invalid loan amount.\n");
        return 1;
    }

    printf("Enter the interest rate (up to %.2f%%): ", MAX_INTEREST_RATE);
    scanf("%lf", &interest_rate);

    if (interest_rate <= 0 || interest_rate > MAX_INTEREST_RATE) {
        printf("Invalid interest rate.\n");
        return 1;
    }

    printf("Enter the term in months (up to %d): ", MAX_MONTHLY_PAYMENT);
    scanf("%d", &term_months);

    if (term_months <= 0 || term_months > MAX_MONTHLY_PAYMENT) {
        printf("Invalid term.\n");
        return 1;
    }

    loan.loan_amount = loan_amount;
    loan.interest_rate = interest_rate;
    loan.term_months = term_months;

    calculate_monthly_payment(&loan);

    printf("\nLoan Summary:\n");
    print_loan_summary(&loan);

    return 0;
}