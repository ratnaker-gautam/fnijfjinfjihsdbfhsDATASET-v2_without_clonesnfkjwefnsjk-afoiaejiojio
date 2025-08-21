//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define RATE 0.05
#define MAX_YEARS 30
#define MAX_AMOUNT 1000000

int main() {
    double loan_amount, interest_rate, monthly_payment, total_interest, total_payment;
    int num_years, num_months, i;

    printf("Welcome to the Mortgage Calculator 3000!\n");
    printf("Please enter the loan amount: ");
    scanf("%lf", &loan_amount);

    if (loan_amount <= 0) {
        printf("Invalid input. Loan amount must be greater than zero.\n");
        return 1;
    }

    printf("Please enter the interest rate: ");
    scanf("%lf", &interest_rate);

    if (interest_rate <= 0 || interest_rate >= 1) {
        printf("Invalid input. Interest rate must be between 0 and 1.\n");
        return 1;
    }

    printf("Please enter the number of years: ");
    scanf("%d", &num_years);

    if (num_years < 1 || num_years > MAX_YEARS) {
        printf("Invalid input. Number of years must be between 1 and %d.\n", MAX_YEARS);
        return 1;
    }

    num_months = num_years * 12;
    monthly_payment = (loan_amount * RATE) / (1 - pow(1 + RATE, -num_months));
    total_interest = (monthly_payment * num_months) - loan_amount;
    total_payment = monthly_payment * num_months;

    printf("Monthly payment: $%.2lf\n", monthly_payment);
    printf("Total interest paid: $%.2lf\n", total_interest);
    printf("Total payment: $%.2lf\n", total_payment);

    for (i = 1; i <= num_years * 12; i++) {
        double balance = loan_amount - (i * monthly_payment);
        double interest = balance * RATE;
        double principal = monthly_payment - interest;
        printf("%d: Balance = $%.2lf, Interest = $%.2lf, Principal = $%.2lf\n",
               i, balance, interest, principal);
    }

    return 0;
}