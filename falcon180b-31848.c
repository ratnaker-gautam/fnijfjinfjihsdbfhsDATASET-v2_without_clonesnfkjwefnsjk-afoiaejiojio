//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LOAN_TERM 30

struct loan {
    double principal;
    double interest_rate;
    int term;
};

double calculate_monthly_payment(struct loan loan) {
    double monthly_interest_rate = loan.interest_rate / 12;
    int num_months = loan.term * 12;
    double divisor = pow(1 + monthly_interest_rate, num_months);
    double monthly_payment = (loan.principal * monthly_interest_rate) / (divisor - 1);
    return monthly_payment;
}

double calculate_total_interest(struct loan loan) {
    int num_months = loan.term * 12;
    double monthly_interest_rate = loan.interest_rate / 12;
    double divisor = pow(1 + monthly_interest_rate, num_months);
    double total_interest = (loan.principal * monthly_interest_rate * num_months) / (divisor - 1);
    return total_interest;
}

void print_loan_summary(struct loan loan) {
    printf("Loan Summary:\n");
    printf("Principal: $%.2f\n", loan.principal);
    printf("Interest Rate: %.2f%%\n", loan.interest_rate * 100);
    printf("Loan Term: %d years\n", loan.term);
    printf("Monthly Payment: $%.2f\n", calculate_monthly_payment(loan));
    printf("Total Interest: $%.2f\n", calculate_total_interest(loan));
}

int main() {
    struct loan loan;
    char input[100];

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the following information:\n");

    printf("Principal: ");
    scanf("%lf", &loan.principal);

    printf("Interest Rate: ");
    scanf("%lf", &loan.interest_rate);

    printf("Loan Term (in years): ");
    scanf("%d", &loan.term);

    if (loan.term > MAX_LOAN_TERM) {
        printf("Error: Loan term cannot exceed %d years.\n", MAX_LOAN_TERM);
        return 1;
    }

    print_loan_summary(loan);

    return 0;
}