//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265359

// Function to calculate monthly payment
double calculate_monthly_payment(double principal_amount, double interest_rate, int number_of_months) {
    double monthly_payment = (principal_amount * interest_rate) / (1 - pow(1 + interest_rate, -number_of_months));
    return monthly_payment;
}

// Function to calculate total interest
double calculate_total_interest(double principal_amount, double interest_rate, int number_of_months) {
    double total_interest = (principal_amount * interest_rate * number_of_months) / (1 - pow(1 + interest_rate, -number_of_months));
    return total_interest;
}

// Function to calculate total payment
double calculate_total_payment(double principal_amount, double interest_rate, int number_of_months) {
    double monthly_payment = calculate_monthly_payment(principal_amount, interest_rate, number_of_months);
    double total_payment = monthly_payment * number_of_months;
    return total_payment;
}

int main() {
    double principal_amount, interest_rate, number_of_months;

    // Get user input
    printf("Enter principal amount: ");
    scanf("%lf", &principal_amount);

    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter number of months: ");
    scanf("%d", &number_of_months);

    // Calculate monthly payment, total interest and total payment
    double monthly_payment = calculate_monthly_payment(principal_amount, interest_rate, number_of_months);
    double total_interest = calculate_total_interest(principal_amount, interest_rate, number_of_months);
    double total_payment = calculate_total_payment(principal_amount, interest_rate, number_of_months);

    // Print results
    printf("Monthly Payment: $%.2lf\n", monthly_payment);
    printf("Total Interest: $%.2lf\n", total_interest);
    printf("Total Payment: $%.2lf\n", total_payment);

    return 0;
}