//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function prototypes
double calculate_monthly_payment(double principal, double interest_rate, int years);
double calculate_total_interest(double principal, double interest_rate, int years);
double calculate_total_cost(double principal, double interest_rate, int years);

int main() {
    // Get user input
    double principal;
    double interest_rate;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount: ");
    scanf("%lf", &principal);
    printf("Please enter the interest rate: ");
    scanf("%lf", &interest_rate);
    printf("Please enter the number of years: ");
    scanf("%d", &years);

    // Calculate monthly payment
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, years);

    // Calculate total interest
    double total_interest = calculate_total_interest(principal, interest_rate, years);

    // Calculate total cost
    double total_cost = calculate_total_cost(principal, interest_rate, years);

    // Print results
    printf("\nMonthly Payment: $%.2lf\n", monthly_payment);
    printf("Total Interest: $%.2lf\n", total_interest);
    printf("Total Cost: $%.2lf\n", total_cost);

    return 0;
}

// Calculates the monthly payment for a mortgage
double calculate_monthly_payment(double principal, double interest_rate, int years) {
    double monthly_rate = interest_rate / 1200;
    double num_months = years * 12;
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));

    return monthly_payment;
}

// Calculates the total interest paid over the life of a mortgage
double calculate_total_interest(double principal, double interest_rate, int years) {
    double monthly_rate = interest_rate / 1200;
    double num_months = years * 12;
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    double total_interest = (monthly_payment * num_months) - principal;

    return total_interest;
}

// Calculates the total cost of a mortgage (principal + total interest)
double calculate_total_cost(double principal, double interest_rate, int years) {
    double monthly_rate = interest_rate / 1200;
    double num_months = years * 12;
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    double total_interest = (monthly_payment * num_months) - principal;
    double total_cost = principal + total_interest;

    return total_cost;
}