//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MIN_PRINCIPAL 1000
#define MAX_PRINCIPAL 1000000
#define MIN_INTEREST 0.01
#define MAX_INTEREST 0.15
#define MIN_TERM 5
#define MAX_TERM 30

// Function to calculate mortgage payment
double calculate_mortgage_payment(double principal, double interest_rate, int term) {
    double monthly_interest_rate = interest_rate / 12.0;
    double monthly_payment = pow(1 + monthly_interest_rate, term) * monthly_interest_rate * principal / (1 - pow(1 + monthly_interest_rate, term));
    return monthly_payment;
}

int main() {
    double principal, interest_rate, monthly_payment;
    int term;

    printf("Welcome to the Mortgage Payment Calculator!\n");
    printf("Enter the loan amount (min: $%d, max: $%d): $", MIN_PRINCIPAL, MAX_PRINCIPAL);
    scanf("%lf", &principal);

    while (principal < MIN_PRINCIPAL || principal > MAX_PRINCIPAL) {
        printf("Invalid loan amount. Please enter a value between $%d and $%d: $", MIN_PRINCIPAL, MAX_PRINCIPAL);
        scanf("%lf", &principal);
    }

    printf("Enter the annual interest rate (min: %%.2f%%, max: %%.2f%%): %.2f%%", MIN_INTEREST * 100, MAX_INTEREST * 100, MIN_INTEREST * 100);
    scanf("%lf", &interest_rate);

    while (interest_rate < MIN_INTEREST || interest_rate > MAX_INTEREST) {
        printf("Invalid interest rate. Please enter a value between %%.2f%% and %%.2f%%: %.2f%%", MIN_INTEREST * 100, MAX_INTEREST * 100, MIN_INTEREST * 100);
        scanf("%lf", &interest_rate);
    }

    interest_rate /= 100.0;

    printf("Enter the loan term in years (min: %d, max: %d): ", MIN_TERM, MAX_TERM);
    scanf("%d", &term);

    while (term < MIN_TERM || term > MAX_TERM) {
        printf("Invalid loan term. Please enter a value between %d and %d: ", MIN_TERM, MAX_TERM);
        scanf("%d", &term);
    }

    monthly_payment = calculate_mortgage_payment(principal, interest_rate, term);

    printf("Your monthly mortgage payment is: $%.2f\n", monthly_payment);

    return 0;
}