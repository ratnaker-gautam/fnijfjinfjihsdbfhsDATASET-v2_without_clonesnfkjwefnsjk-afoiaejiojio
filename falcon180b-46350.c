//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Function to calculate mortgage payment
double mortgage_payment(double principal, double interest_rate, int term) {
    double payment;

    // Check for invalid input
    if (principal <= 0 || interest_rate < 0 || term <= 0) {
        printf("Invalid input!\n");
        exit(1);
    }

    // Calculate payment
    payment = principal * interest_rate / (1 - pow(1 + interest_rate, -term));

    return payment;
}

// Function to calculate total interest paid
double total_interest_paid(double principal, double interest_rate, int term) {
    double interest;

    // Check for invalid input
    if (principal <= 0 || interest_rate < 0 || term <= 0) {
        printf("Invalid input!\n");
        exit(1);
    }

    // Calculate interest
    interest = principal * interest_rate * term;

    return interest;
}

int main() {
    double principal, interest_rate, payment, total_interest;
    int term;

    // Get input from user
    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter loan term in years: ");
    scanf("%d", &term);

    // Calculate mortgage payment
    payment = mortgage_payment(principal, interest_rate, term);

    // Calculate total interest paid
    total_interest = total_interest_paid(principal, interest_rate, term);

    // Print results
    printf("Monthly mortgage payment: $%.2f\n", payment);
    printf("Total interest paid: $%.2f\n", total_interest);

    return 0;
}