//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate the monthly payment for a mortgage
double calculate_monthly_payment(double principal, double interest_rate, int term) {
    // Convert interest rate to monthly rate
    double monthly_rate = interest_rate / 1200;

    // Calculate number of months
    int num_months = term * 12;

    // Calculate monthly payment
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));

    return monthly_payment;
}

// Function to calculate the total interest paid over the life of the mortgage
double calculate_total_interest(double principal, double interest_rate, int term) {
    // Convert interest rate to monthly rate
    double monthly_rate = interest_rate / 1200;

    // Calculate number of months
    int num_months = term * 12;

    // Calculate monthly payment
    double monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));

    // Calculate total interest paid
    double total_interest = (monthly_payment * num_months) - principal;

    return total_interest;
}

int main() {
    double principal, interest_rate, term;

    // Get input from user
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter the term (in years): ");
    scanf("%d", &term);

    // Calculate monthly payment and total interest paid
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_interest = calculate_total_interest(principal, interest_rate, term);

    // Display results
    printf("Monthly payment: $%.2f\n", monthly_payment);
    printf("Total interest paid: $%.2f\n", total_interest);

    return 0;
}