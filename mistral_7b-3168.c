//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define MONTHS_PER_YEAR 12
#define LOAN_TERM_MIN 5
#define LOAN_TERM_MAX 30
#define INTEREST_RATE_MIN 1.0
#define INTEREST_RATE_MAX 15.0

// Function prototypes
double calculate_monthly_payment(double principal, double annual_interest_rate, int loan_term);
double calculate_total_payment(double monthly_payment, int num_payments);
double calculate_total_interest(double monthly_payment, double principal, int num_payments);

int main() {
    int loan_term;
    double principal, annual_interest_rate, monthly_payment, total_payment, total_interest;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Enter the loan amount: $");
    scanf("%lf", &principal);
    printf("Enter the loan term in years: ");
    scanf("%d", &loan_term);
    if (loan_term < LOAN_TERM_MIN || loan_term > LOAN_TERM_MAX) {
        printf("Invalid loan term. Please enter a term between %d and %d years.\n", LOAN_TERM_MIN, LOAN_TERM_MAX);
        return 1;
    }
    printf("Enter the annual interest rate: %\n");
    scanf("%lf", &annual_interest_rate);
    if (annual_interest_rate < INTEREST_RATE_MIN || annual_interest_rate > INTEREST_RATE_MAX) {
        printf("Invalid interest rate. Please enter an interest rate between %% and %%. \n", INTEREST_RATE_MIN, INTEREST_RATE_MAX);
        return 1;
    }

    monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, loan_term);
    total_payment = calculate_total_payment(monthly_payment, pow(MONTHS_PER_YEAR, loan_term));
    total_interest = calculate_total_interest(monthly_payment, principal, pow(MONTHS_PER_YEAR, loan_term));

    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Payment: $%.2f\n", total_payment);
    printf("Total Interest: $%.2f\n", total_interest);

    return 0;
}

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double annual_interest_rate, int loan_term) {
    double monthly_interest_rate = annual_interest_rate / MONTHS_PER_YEAR;
    double monthly_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -loan_term));
    return monthly_payment;
}

// Function to calculate total payment
double calculate_total_payment(double monthly_payment, int num_payments) {
    return monthly_payment * num_payments;
}

// Function to calculate total interest
double calculate_total_interest(double monthly_payment, double principal, int num_payments) {
    double total_interest = 0.0;
    for (int i = 1; i <= num_payments; i++) {
        double interest = monthly_payment - (principal / num_payments) * i;
        total_interest += interest;
    }
    return total_interest;
}