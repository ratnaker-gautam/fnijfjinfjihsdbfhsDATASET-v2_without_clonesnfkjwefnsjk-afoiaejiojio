//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: immersive
#include <stdio.h>
#include <math.h>

// Define variables
double principal;
double interest_rate;
double term;
double monthly_payment;
double total_interest;
double total_payment;

// Define functions
double calculate_monthly_payment(double principal, double interest_rate, double term) {
    double monthly_rate = interest_rate / 12;
    double num_months = term * 12;
    return (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
}

double calculate_total_interest(double principal, double interest_rate, double term) {
    double monthly_rate = interest_rate / 12;
    double num_months = term * 12;
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    return (monthly_payment * num_months) - principal;
}

double calculate_total_payment(double principal, double interest_rate, double term) {
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_payment = monthly_payment * term;
    return total_payment;
}

int main() {
    // Prompt user for input
    printf("Enter principal: ");
    scanf("%lf", &principal);
    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);
    printf("Enter term (in years): ");
    scanf("%lf", &term);

    // Calculate monthly payment
    monthly_payment = calculate_monthly_payment(principal, interest_rate, term);

    // Calculate total interest
    total_interest = calculate_total_interest(principal, interest_rate, term);

    // Calculate total payment
    total_payment = calculate_total_payment(principal, interest_rate, term);

    // Display results
    printf("Monthly payment: $%.2lf\n", monthly_payment);
    printf("Total interest: $%.2lf\n", total_interest);
    printf("Total payment: $%.2lf\n", total_payment);

    return 0;
}