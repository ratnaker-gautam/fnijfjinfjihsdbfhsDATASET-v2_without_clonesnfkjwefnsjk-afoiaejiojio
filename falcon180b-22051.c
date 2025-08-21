//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_TERM 360

struct loan {
    double principal;
    double interest_rate;
    int term;
    double monthly_payment;
};

double calculate_monthly_payment(double principal, double interest_rate, int term) {
    double payment = (principal * interest_rate) / (1 - pow(1 + interest_rate, -term));
    return payment;
}

void print_loan_details(struct loan loan) {
    printf("Principal: $%.2f\n", loan.principal);
    printf("Interest Rate: %.2f%%\n", loan.interest_rate * 100);
    printf("Term: %d months\n", loan.term);
    printf("Monthly Payment: $%.2f\n", loan.monthly_payment);
}

int main() {
    struct loan loan;
    double principal, interest_rate;
    int term;

    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter term: ");
    scanf("%d", &term);

    if (term > MAX_TERM) {
        printf("Term should not exceed %d months.\n", MAX_TERM);
        return 1;
    }

    loan.principal = principal;
    loan.interest_rate = interest_rate;
    loan.term = term;
    loan.monthly_payment = calculate_monthly_payment(principal, interest_rate, term);

    printf("Loan Details:\n");
    print_loan_details(loan);

    return 0;
}