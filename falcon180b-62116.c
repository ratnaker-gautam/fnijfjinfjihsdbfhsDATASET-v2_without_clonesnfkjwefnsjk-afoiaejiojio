//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the loan amount, interest rate, and loan term
#define LOAN_AMOUNT 250000.0
#define INTEREST_RATE 0.04
#define LOAN_TERM 30

// Function to calculate the monthly payment
double calculate_monthly_payment(double loan_amount, double interest_rate, int loan_term) {
    double monthly_rate = interest_rate / 1200;
    double monthly_payment = (loan_amount * monthly_rate) / (1 - pow(1 + monthly_rate, -loan_term));
    return monthly_payment;
}

// Function to calculate the total interest paid
double calculate_total_interest(double loan_amount, double interest_rate, int loan_term) {
    double monthly_rate = interest_rate / 1200;
    double monthly_payment = (loan_amount * monthly_rate) / (1 - pow(1 + monthly_rate, -loan_term));
    double total_interest = (monthly_payment * loan_term) - loan_amount;
    return total_interest;
}

// Function to calculate the amortization schedule
void calculate_amortization_schedule(double loan_amount, double interest_rate, int loan_term) {
    double monthly_rate = interest_rate / 1200;
    double monthly_payment = (loan_amount * monthly_rate) / (1 - pow(1 + monthly_rate, -loan_term));
    double total_interest = (monthly_payment * loan_term) - loan_amount;
    printf("Monthly payment: $%.2f\n", monthly_payment);
    printf("Total interest paid: $%.2f\n", total_interest);

    int year, month;
    for (year = 1; year <= loan_term; year++) {
        for (month = 1; month <= 12; month++) {
            double principal = monthly_payment - (monthly_payment * (month - 1) / 12);
            double interest = monthly_payment - principal;
            double balance = loan_amount - (monthly_payment * (year - 1) * 12 + principal * (month - 1));
            printf("Year %d, Month %d: Payment $%.2f, Principal $%.2f, Interest $%.2f, Balance $%.2f\n", year, month, monthly_payment, principal, interest, balance);
        }
    }
}

int main() {
    printf("Welcome to the Sherlock Holmes Mortgage Calculator!\n");
    printf("Loan amount: $250,000\n");
    printf("Interest rate: 4%%\n");
    printf("Loan term: 30 years\n");

    calculate_monthly_payment(LOAN_AMOUNT, INTEREST_RATE, LOAN_TERM);
    calculate_total_interest(LOAN_AMOUNT, INTEREST_RATE, LOAN_TERM);
    calculate_amortization_schedule(LOAN_AMOUNT, INTEREST_RATE, LOAN_TERM);

    return 0;
}