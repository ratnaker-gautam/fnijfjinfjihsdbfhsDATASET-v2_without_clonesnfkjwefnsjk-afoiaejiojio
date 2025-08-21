//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structure to store mortgage details
struct Mortgage {
    double principal; // Principal amount
    double interest_rate; // Interest rate as decimal (e.g. 0.05 for 5%)
    double loan_term; // Loan term in years
};

// Function to calculate monthly mortgage payment
double calculate_monthly_payment(struct Mortgage *m) {
    double monthly_payment;
    double loan_amount = m->principal;
    double interest_rate = m->interest_rate / 12.0;
    double loan_term = m->loan_term * 12;

    // Formula for monthly mortgage payment
    monthly_payment = loan_amount * (interest_rate / (1 - pow(1 + interest_rate, -loan_term))) / (1 + interest_rate);

    return monthly_payment;
}

// Function to calculate total interest paid
double calculate_total_interest(struct Mortgage *m) {
    double total_interest;
    double monthly_payment = calculate_monthly_payment(m);
    double loan_amount = m->principal;
    double interest_rate = m->interest_rate / 12.0;
    double loan_term = m->loan_term * 12;

    // Formula for total interest paid
    total_interest = (monthly_payment - loan_amount) * loan_term;

    return total_interest;
}

// Function to calculate total payment
double calculate_total_payment(struct Mortgage *m) {
    double total_payment;
    double monthly_payment = calculate_monthly_payment(m);
    double loan_amount = m->principal;
    double interest_rate = m->interest_rate / 12.0;
    double loan_term = m->loan_term * 12;

    // Formula for total payment
    total_payment = monthly_payment * loan_term;

    return total_payment;
}

int main() {
    // Create a mortgage structure
    struct Mortgage m;
    m.principal = 100000; // $100,000
    m.interest_rate = 0.05; // 5% interest rate
    m.loan_term = 30; // 30-year loan term

    // Calculate monthly, total interest, and total payment
    double monthly_payment = calculate_monthly_payment(&m);
    double total_interest = calculate_total_interest(&m);
    double total_payment = calculate_total_payment(&m);

    // Print results
    printf("Monthly payment: $%.2f\n", monthly_payment);
    printf("Total interest: $%.2f\n", total_interest);
    printf("Total payment: $%.2f\n", total_payment);

    return 0;
}