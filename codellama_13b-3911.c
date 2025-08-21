//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: happy
#include <stdio.h>

// Define constants
#define PI 3.14159
#define MONTHS_IN_YEAR 12

// Define structure for mortgage data
struct Mortgage {
    float principal;
    float interest_rate;
    int term_years;
    int term_months;
};

// Function to calculate the monthly payment
float calculate_monthly_payment(struct Mortgage mortgage) {
    float monthly_payment = mortgage.principal * mortgage.interest_rate / (1 - pow(1 + mortgage.interest_rate, -mortgage.term_months));
    return monthly_payment;
}

// Function to calculate the total interest paid
float calculate_total_interest_paid(struct Mortgage mortgage) {
    float total_interest_paid = calculate_monthly_payment(mortgage) * mortgage.term_months - mortgage.principal;
    return total_interest_paid;
}

// Function to calculate the total amount paid
float calculate_total_amount_paid(struct Mortgage mortgage) {
    float total_amount_paid = calculate_monthly_payment(mortgage) * mortgage.term_months;
    return total_amount_paid;
}

int main() {
    // Initialize mortgage data
    struct Mortgage mortgage;
    mortgage.principal = 100000.00;
    mortgage.interest_rate = 0.06;
    mortgage.term_years = 15;
    mortgage.term_months = mortgage.term_years * MONTHS_IN_YEAR;

    // Calculate monthly payment
    float monthly_payment = calculate_monthly_payment(mortgage);
    printf("Monthly payment: $%.2f\n", monthly_payment);

    // Calculate total interest paid
    float total_interest_paid = calculate_total_interest_paid(mortgage);
    printf("Total interest paid: $%.2f\n", total_interest_paid);

    // Calculate total amount paid
    float total_amount_paid = calculate_total_amount_paid(mortgage);
    printf("Total amount paid: $%.2f\n", total_amount_paid);

    return 0;
}