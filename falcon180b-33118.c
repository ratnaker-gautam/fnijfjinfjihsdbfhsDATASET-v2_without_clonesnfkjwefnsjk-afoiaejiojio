//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_LOAN_TERM 30
#define MAX_LOAN_AMOUNT 1000000

// Function to calculate monthly payment
double calculate_monthly_payment(double loan_amount, double interest_rate, int loan_term) {
    double monthly_interest_rate;
    double monthly_payment;

    monthly_interest_rate = interest_rate / 1200;
    monthly_payment = (loan_amount * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -loan_term * 12));

    return monthly_payment;
}

int main() {
    double loan_amount, down_payment, interest_rate, monthly_payment, total_interest;
    int loan_term;

    // Get user input for loan amount, down payment, interest rate, and loan term
    printf("Enter the loan amount: ");
    scanf("%lf", &loan_amount);

    printf("Enter the down payment amount: ");
    scanf("%lf", &down_payment);

    printf("Enter the interest rate (in percentage): ");
    scanf("%lf", &interest_rate);

    printf("Enter the loan term (in years): ");
    scanf("%d", &loan_term);

    if (loan_term > MAX_LOAN_TERM) {
        printf("Sorry, the maximum loan term is %d years.\n", MAX_LOAN_TERM);
        return 1;
    }

    if (interest_rate < 0 || interest_rate > 100) {
        printf("Invalid interest rate.\n");
        return 1;
    }

    if (loan_amount > MAX_LOAN_AMOUNT) {
        printf("Sorry, the maximum loan amount is $%d.\n", MAX_LOAN_AMOUNT);
        return 1;
    }

    // Calculate monthly payment
    monthly_payment = calculate_monthly_payment(loan_amount, interest_rate, loan_term);

    // Calculate total interest paid over the life of the loan
    total_interest = (monthly_payment * loan_term * 12) - loan_amount;

    // Print results
    printf("Monthly payment: $%.2lf\n", monthly_payment);
    printf("Total interest paid: $%.2lf\n", total_interest);

    return 0;
}