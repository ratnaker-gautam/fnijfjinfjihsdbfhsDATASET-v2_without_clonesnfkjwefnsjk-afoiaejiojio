//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
void mortgage_calculator(double principal, double interest_rate, int term);
double calculate_monthly_payment(double principal, double interest_rate, int term);
double calculate_total_cost(double monthly_payment, int term);

int main() {
    double principal;
    double interest_rate;
    int term;

    // Get input from user
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter the term in years: ");
    scanf("%d", &term);

    // Calculate monthly payment
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);

    // Calculate total cost
    double total_cost = calculate_total_cost(monthly_payment, term);

    // Print results
    printf("Monthly Payment: $%.2lf\n", monthly_payment);
    printf("Total Cost: $%.2lf\n", total_cost);

    return 0;
}

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int term) {
    double monthly_interest_rate = interest_rate / 1200;
    double term_in_months = term * 12;
    double monthly_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -term_in_months));

    return monthly_payment;
}

// Function to calculate total cost
double calculate_total_cost(double monthly_payment, int term) {
    double total_cost = monthly_payment * term;

    return total_cost;
}

// Function to display mortgage calculator
void mortgage_calculator(double principal, double interest_rate, int term) {
    printf("Mortgage Calculator\n");
    printf("Principal: $%.2lf\n", principal);
    printf("Interest Rate: %.2lf%%\n", interest_rate * 100);
    printf("Term: %d years\n", term);
}