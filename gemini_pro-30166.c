//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure for the mortgage calculator
struct mortgage {
    double principal;           // The total amount of the loan
    double interest_rate;       // The annual interest rate
    int term;                   // The length of the loan in years
    double monthly_payment;     // The monthly payment amount
    double total_interest;      // The total interest paid over the life of the loan
};

// Function to calculate the monthly payment
double calculate_monthly_payment(struct mortgage *m) {
    double r = m->interest_rate / 12 / 100;  // Monthly interest rate
    double n = m->term * 12;                  // Total number of months
    return m->principal * (r * pow((1 + r), n)) / (pow((1 + r), n) - 1);
}

// Function to calculate the total interest paid
double calculate_total_interest(struct mortgage *m) {
    return m->monthly_payment * m->term * 12 - m->principal;
}

// Function to print the mortgage information
void print_mortgage_info(struct mortgage *m) {
    printf("Principal: $%.2f\n", m->principal);
    printf("Interest rate: %.2f%%\n", m->interest_rate);
    printf("Term: %d years\n", m->term);
    printf("Monthly payment: $%.2f\n", m->monthly_payment);
    printf("Total interest: $%.2f\n", m->total_interest);
}

// Main function
int main() {
    // Create a new mortgage calculator
    struct mortgage m;

    // Get the user input
    printf("Enter the principal amount: ");
    scanf("%lf", &m.principal);
    printf("Enter the annual interest rate: ");
    scanf("%lf", &m.interest_rate);
    printf("Enter the loan term in years: ");
    scanf("%d", &m.term);

    // Calculate the monthly payment and total interest
    m.monthly_payment = calculate_monthly_payment(&m);
    m.total_interest = calculate_total_interest(&m);

    // Print the mortgage information
    print_mortgage_info(&m);

    return 0;
}