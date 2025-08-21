//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: optimized
// C Mortgage Calculator Example Program
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the struct for the mortgage
typedef struct {
    double principal;
    double interest_rate;
    int years;
    int payments;
} Mortgage;

// Define the struct for the mortgage calculation
typedef struct {
    double monthly_payment;
    double total_interest;
    double total_cost;
} MortgageCalc;

// Calculate the monthly payment
void calculate_monthly_payment(Mortgage *m, MortgageCalc *c) {
    c->monthly_payment = m->principal * (m->interest_rate / (1 - pow(1 + m->interest_rate, -m->payments)));
    c->total_interest = c->monthly_payment - m->principal;
    c->total_cost = c->monthly_payment * m->payments;
}

// Print the results
void print_results(MortgageCalc *c) {
    printf("Monthly Payment: %.2f\n", c->monthly_payment);
    printf("Total Interest: %.2f\n", c->total_interest);
    printf("Total Cost: %.2f\n", c->total_cost);
}

// Main function
int main() {
    Mortgage m;
    MortgageCalc c;

    // Get the user input
    printf("Enter the principal amount: ");
    scanf("%lf", &m.principal);
    printf("Enter the interest rate: ");
    scanf("%lf", &m.interest_rate);
    printf("Enter the number of years: ");
    scanf("%d", &m.years);
    printf("Enter the number of payments: ");
    scanf("%d", &m.payments);

    // Calculate the monthly payment
    calculate_monthly_payment(&m, &c);

    // Print the results
    print_results(&c);

    return 0;
}