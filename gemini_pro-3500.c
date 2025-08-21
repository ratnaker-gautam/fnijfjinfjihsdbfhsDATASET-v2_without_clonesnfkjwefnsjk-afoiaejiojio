//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a mortgage
struct mortgage {
    double principal;   // The amount of money borrowed
    double interest_rate; // The annual interest rate (as a percentage)
    int term;            // The number of years over which the loan is repaid
    double monthly_payment; // The monthly payment amount
    double total_interest;  // The total amount of interest paid over the life of the loan
    double total_cost;     // The total cost of the loan (principal + interest)
};

// Calculate the monthly payment for a mortgage
double calculate_monthly_payment(struct mortgage *m) {
    double r = m->interest_rate / 100 / 12; // Convert the annual interest rate to a monthly rate
    double n = m->term * 12; // Convert the term from years to months
    double p = m->principal; // The principal amount

    // Calculate the monthly payment using the formula:
    // m = p * (r * (1 + r)^n) / ((1 + r)^n - 1)
    double monthly_payment = p * (r * pow(1 + r, n)) / (pow(1 + r, n) - 1);

    return monthly_payment;
}

// Calculate the total interest paid over the life of a mortgage
double calculate_total_interest(struct mortgage *m) {
    double total_interest = m->monthly_payment * m->term * 12 - m->principal;

    return total_interest;
}

// Calculate the total cost of a mortgage
double calculate_total_cost(struct mortgage *m) {
    double total_cost = m->principal + m->total_interest;

    return total_cost;
}

// Print the details of a mortgage
void print_mortgage(struct mortgage *m) {
    printf("Principal: $%.2f\n", m->principal);
    printf("Interest rate: %.2f%%\n", m->interest_rate);
    printf("Term: %d years\n", m->term);
    printf("Monthly payment: $%.2f\n", m->monthly_payment);
    printf("Total interest: $%.2f\n", m->total_interest);
    printf("Total cost: $%.2f\n", m->total_cost);
}

int main() {
    // Get the user input
    double principal;
    double interest_rate;
    int term;

    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", &interest_rate);

    printf("Enter the term (in years): ");
    scanf("%d", &term);

    // Create a mortgage struct
    struct mortgage m;
    m.principal = principal;
    m.interest_rate = interest_rate;
    m.term = term;

    // Calculate the monthly payment
    m.monthly_payment = calculate_monthly_payment(&m);

    // Calculate the total interest
    m.total_interest = calculate_total_interest(&m);

    // Calculate the total cost
    m.total_cost = calculate_total_cost(&m);

    // Print the details of the mortgage
    print_mortgage(&m);

    return 0;
}