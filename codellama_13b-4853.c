//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Struct to store mortgage details
typedef struct {
    int principal;
    int interest_rate;
    int term_years;
} Mortgage;

// Function to calculate monthly mortgage payment
float calculate_monthly_payment(Mortgage *mortgage) {
    float monthly_interest_rate = mortgage->interest_rate / 12.0;
    float numerator = mortgage->principal * monthly_interest_rate;
    float denominator = 1 - pow(1 + monthly_interest_rate, -mortgage->term_years * 12);
    return numerator / denominator;
}

// Function to calculate total amount paid
float calculate_total_amount_paid(Mortgage *mortgage) {
    return calculate_monthly_payment(mortgage) * mortgage->term_years * 12;
}

// Function to calculate total interest paid
float calculate_total_interest_paid(Mortgage *mortgage) {
    return calculate_total_amount_paid(mortgage) - mortgage->principal;
}

int main() {
    // Get mortgage details from user
    Mortgage mortgage;
    printf("Enter the principal amount: ");
    scanf("%d", &mortgage.principal);
    printf("Enter the interest rate: ");
    scanf("%d", &mortgage.interest_rate);
    printf("Enter the term in years: ");
    scanf("%d", &mortgage.term_years);

    // Calculate monthly payment and total amount paid
    float monthly_payment = calculate_monthly_payment(&mortgage);
    float total_amount_paid = calculate_total_amount_paid(&mortgage);

    // Calculate total interest paid
    float total_interest_paid = calculate_total_interest_paid(&mortgage);

    // Print results
    printf("Monthly payment: $%.2f\n", monthly_payment);
    printf("Total amount paid: $%.2f\n", total_amount_paid);
    printf("Total interest paid: $%.2f\n", total_interest_paid);

    return 0;
}