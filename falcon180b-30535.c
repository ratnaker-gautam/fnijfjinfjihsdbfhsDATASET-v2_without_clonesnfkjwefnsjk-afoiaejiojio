//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_LOAN_AMOUNT 1000000.00
#define MAX_LOAN_TERM 30
#define MAX_INTEREST_RATE 10.00

typedef struct {
    double loan_amount;
    int loan_term;
    double interest_rate;
    double monthly_payment;
    double total_interest;
} Loan;

void calculate_monthly_payment(Loan* loan) {
    double monthly_interest_rate = loan->interest_rate / 12.0;
    double numerator = pow(1 + monthly_interest_rate, loan->loan_term * 12.0);
    double denominator = (1 - pow(1 + monthly_interest_rate, loan->loan_term * 12.0));
    loan->monthly_payment = (loan->loan_amount * monthly_interest_rate) * numerator / denominator;
}

void calculate_total_interest(Loan* loan) {
    double monthly_payment = loan->monthly_payment;
    double monthly_interest = loan->monthly_payment - (loan->loan_amount / loan->loan_term);
    loan->total_interest = monthly_interest * (loan->loan_term * 12.0);
}

int main() {
    Loan loan;
    char input[100];

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the loan amount: ");
    scanf("%lf", &loan.loan_amount);

    while (loan.loan_amount > MAX_LOAN_AMOUNT) {
        printf("Loan amount is too high. Please enter a lower amount: ");
        scanf("%lf", &loan.loan_amount);
    }

    printf("Please enter the loan term (in years): ");
    scanf("%d", &loan.loan_term);

    while (loan.loan_term > MAX_LOAN_TERM) {
        printf("Loan term is too long. Please enter a shorter term: ");
        scanf("%d", &loan.loan_term);
    }

    printf("Please enter the interest rate: ");
    scanf("%lf", &loan.interest_rate);

    while (loan.interest_rate > MAX_INTEREST_RATE) {
        printf("Interest rate is too high. Please enter a lower rate: ");
        scanf("%lf", &loan.interest_rate);
    }

    calculate_monthly_payment(&loan);
    calculate_total_interest(&loan);

    printf("\nMonthly Payment: $%.2lf\n", loan.monthly_payment);
    printf("Total Interest: $%.2lf\n", loan.total_interest);

    return 0;
}