//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOAN_TERM 30
#define MAX_LOAN_AMOUNT 1000000
#define MAX_INTEREST_RATE 20

typedef struct {
    char name[50];
    double loan_amount;
    int loan_term;
    double interest_rate;
} Loan;

void print_loan_details(Loan loan) {
    printf("Name: %s\n", loan.name);
    printf("Loan Amount: $%.2f\n", loan.loan_amount);
    printf("Loan Term: %d years\n", loan.loan_term);
    printf("Interest Rate: %.2f%%\n", loan.interest_rate * 100);
}

void calculate_monthly_payment(Loan loan) {
    double monthly_interest_rate = loan.interest_rate / 1200;
    double denominator = (1 - pow(1 + monthly_interest_rate, -loan.loan_term * 12));
    double monthly_payment = loan.loan_amount * monthly_interest_rate * denominator / (denominator - 1);

    printf("Monthly Payment: $%.2f\n", monthly_payment);
}

void calculate_total_interest(Loan loan) {
    double monthly_interest_rate = loan.interest_rate / 1200;
    double denominator = (1 - pow(1 + monthly_interest_rate, -loan.loan_term * 12));
    double monthly_payment = loan.loan_amount * monthly_interest_rate * denominator / (denominator - 1);
    double total_interest = (monthly_payment * loan.loan_term * 12) - loan.loan_amount;

    printf("Total Interest: $%.2f\n", total_interest);
}

int main() {
    Loan loan;

    printf("Enter your name: ");
    scanf("%s", loan.name);

    printf("Enter the loan amount: ");
    scanf("%lf", &loan.loan_amount);

    printf("Enter the loan term in years: ");
    scanf("%d", &loan.loan_term);

    printf("Enter the interest rate: ");
    scanf("%lf", &loan.interest_rate);

    if (loan.loan_amount > MAX_LOAN_AMOUNT || loan.loan_term > MAX_LOAN_TERM || loan.interest_rate > MAX_INTEREST_RATE) {
        printf("Invalid input. Please try again.\n");
        return 1;
    }

    printf("Loan Details:\n");
    print_loan_details(loan);

    calculate_monthly_payment(loan);
    calculate_total_interest(loan);

    return 0;
}