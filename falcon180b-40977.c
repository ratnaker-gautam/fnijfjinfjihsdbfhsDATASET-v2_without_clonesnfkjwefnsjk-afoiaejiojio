//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_STRING_LENGTH 50

struct Loan {
    char name[MAX_STRING_LENGTH];
    double principal;
    double interest_rate;
    int term_years;
};

void print_loan_info(struct Loan *loan) {
    printf("Loan Name: %s\n", loan->name);
    printf("Principal: $%.2f\n", loan->principal);
    printf("Interest Rate: %.2f%%\n", loan->interest_rate * 100);
    printf("Term (years): %d\n\n", loan->term_years);
}

double calculate_monthly_payment(double principal, double interest_rate, int term_years) {
    double monthly_rate = interest_rate / 1200;
    int term_months = term_years * 12;
    return (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -term_months));
}

void main() {
    struct Loan loan;
    double monthly_payment;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter your loan information:\n");

    printf("Loan Name: ");
    scanf("%s", loan.name);

    printf("Principal: ");
    scanf("%lf", &loan.principal);

    printf("Interest Rate: ");
    scanf("%lf", &loan.interest_rate);

    printf("Term (years): ");
    scanf("%d", &loan.term_years);

    monthly_payment = calculate_monthly_payment(loan.principal, loan.interest_rate, loan.term_years);

    printf("\nYour monthly payment is: $%.2f\n", monthly_payment);
    print_loan_info(&loan);

    return 0;
}