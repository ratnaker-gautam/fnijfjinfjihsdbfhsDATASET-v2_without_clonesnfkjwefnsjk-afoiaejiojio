//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

#define MAX_LOAN_TERM 30
#define MIN_LOAN_AMOUNT 100000
#define MAX_LOAN_AMOUNT 10000000

int main() {
    double loan_amount, interest_rate, monthly_payment, total_interest, total_payment;
    int loan_term;

    printf("Welcome to the Sherlock Holmes Mortgage Calculator!\n");
    printf("Please enter the loan amount (in GBP): ");
    scanf("%lf", &loan_amount);

    while (loan_amount < MIN_LOAN_AMOUNT || loan_amount > MAX_LOAN_AMOUNT) {
        printf("Invalid loan amount. Please enter a value between %d and %d:\n", MIN_LOAN_AMOUNT, MAX_LOAN_AMOUNT);
        scanf("%lf", &loan_amount);
    }

    printf("Please enter the interest rate (in percentage): ");
    scanf("%lf", &interest_rate);

    while (interest_rate < 0 || interest_rate > 100) {
        printf("Invalid interest rate. Please enter a value between 0 and 100:\n");
        scanf("%lf", &interest_rate);
    }

    printf("Please enter the loan term (in years): ");
    scanf("%d", &loan_term);

    while (loan_term < 1 || loan_term > MAX_LOAN_TERM) {
        printf("Invalid loan term. Please enter a value between 1 and %d:\n", MAX_LOAN_TERM);
        scanf("%d", &loan_term);
    }

    monthly_payment = loan_amount * interest_rate / 1200 * pow(1 + pow(interest_rate, 12 * loan_term), 12 * loan_term) / (1 - pow(1 + pow(interest_rate, 12 * loan_term), -12 * loan_term));
    total_interest = monthly_payment * 12 * loan_term - loan_amount;
    total_payment = monthly_payment * 12 * loan_term;

    printf("\nLoan Amount: £%.2f\n", loan_amount);
    printf("Interest Rate: %.2f%%\n", interest_rate);
    printf("Loan Term: %d years\n", loan_term);
    printf("Monthly Payment: £%.2f\n", monthly_payment);
    printf("Total Interest: £%.2f\n", total_interest);
    printf("Total Payment: £%.2f\n", total_payment);

    return 0;
}