//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int term) {
    double monthly_rate = interest_rate / 1200;
    double num_payments = term * 12;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_payments));
    return payment;
}

// Function to calculate total interest paid
double calculate_total_interest(double principal, double interest_rate, int term) {
    double monthly_rate = interest_rate / 1200;
    double num_payments = term * 12;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_payments));
    double total_interest = (payment * num_payments) - principal;
    return total_interest;
}

// Function to calculate total cost of mortgage
double calculate_total_cost(double principal, double interest_rate, int term) {
    double monthly_rate = interest_rate / 1200;
    double num_payments = term * 12;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_payments));
    double total_interest = (payment * num_payments) - principal;
    double total_cost = principal + total_interest;
    return total_cost;
}

int main() {
    double principal, interest_rate, term;

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate (%): ");
    scanf("%lf", &interest_rate);

    printf("Enter the term in years: ");
    scanf("%d", &term);

    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_interest = calculate_total_interest(principal, interest_rate, term);
    double total_cost = calculate_total_cost(principal, interest_rate, term);

    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Interest Paid: $%.2f\n", total_interest);
    printf("Total Cost of Mortgage: $%.2f\n", total_cost);

    return 0;
}