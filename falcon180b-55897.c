//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

/* Function to calculate monthly mortgage payment */
double calculate_mortgage_payment(double loan_amount, double interest_rate, int loan_term) {
    double monthly_rate, mortgage_payment;

    /* Calculate monthly interest rate */
    monthly_rate = interest_rate / 1200.0;

    /* Calculate mortgage payment */
    mortgage_payment = (loan_amount * monthly_rate) / (1 - pow((1 + monthly_rate), -loan_term));

    return mortgage_payment;
}

/* Function to calculate total interest paid over the life of the loan */
double calculate_total_interest(double loan_amount, double interest_rate, int loan_term) {
    double monthly_rate, monthly_payment, total_interest;

    /* Calculate monthly interest rate */
    monthly_rate = interest_rate / 1200.0;

    /* Calculate monthly payment */
    monthly_payment = (loan_amount * monthly_rate) / (1 - pow((1 + monthly_rate), -loan_term));

    /* Calculate total interest paid */
    total_interest = (monthly_payment * loan_term) - loan_amount;

    return total_interest;
}

/* Function to calculate amortization schedule */
void calculate_amortization_schedule(double loan_amount, double interest_rate, int loan_term) {
    int month, year;
    double monthly_rate, monthly_payment, total_interest, principal, balance;

    /* Calculate monthly interest rate */
    monthly_rate = interest_rate / 1200.0;

    /* Calculate monthly payment */
    monthly_payment = (loan_amount * monthly_rate) / (1 - pow((1 + monthly_rate), -loan_term));

    /* Calculate total interest paid */
    total_interest = (monthly_payment * loan_term) - loan_amount;

    /* Print header */
    printf("Amortization Schedule\n");
    printf("Month\tPayment\tInterest\tPrincipal\tBalance\n");

    /* Print amortization schedule */
    for (month = 1; month <= loan_term; month++) {
        balance = loan_amount;
        principal = monthly_payment - (balance * monthly_rate);
        balance -= principal;

        printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", month, monthly_payment, (balance * monthly_rate), principal, balance);
    }
}

int main() {
    double loan_amount, interest_rate, monthly_payment, total_interest;
    int loan_term;

    /* Get user input */
    printf("Enter loan amount: ");
    scanf("%lf", &loan_amount);

    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter loan term (in months): ");
    scanf("%d", &loan_term);

    /* Calculate mortgage payment */
    monthly_payment = calculate_mortgage_payment(loan_amount, interest_rate, loan_term);

    /* Calculate total interest paid */
    total_interest = calculate_total_interest(loan_amount, interest_rate, loan_term);

    /* Print results */
    printf("Monthly payment: $%.2f\n", monthly_payment);
    printf("Total interest paid: $%.2f\n", total_interest);

    /* Print amortization schedule */
    calculate_amortization_schedule(loan_amount, interest_rate, loan_term);

    return 0;
}