//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure of a mortgage
typedef struct {
    double principal;       // The amount of money borrowed
    double interest_rate;   // The annual interest rate (as a percentage)
    int term;               // The number of years over which the loan will be repaid
    double monthly_payment; // The monthly payment amount
    double total_interest;  // The total amount of interest paid over the life of the loan
    double balance;         // The remaining balance on the loan
} mortgage;

// Calculate the monthly payment for a mortgage
double calculate_monthly_payment(mortgage* m) {
    double r = m->interest_rate / 100 / 12;
    double n = m->term * 12;
    return m->principal * r * pow((1 + r), n) / (pow((1 + r), n) - 1);
}

// Calculate the total interest paid over the life of a mortgage
double calculate_total_interest(mortgage* m) {
    return m->monthly_payment * m->term * 12 - m->principal;
}

// Calculate the remaining balance on a mortgage
double calculate_balance(mortgage* m, int num_payments) {
    double r = m->interest_rate / 100 / 12;
    double n = m->term * 12;
    return m->principal * pow((1 + r), n) / (pow((1 + r), n) - 1) * (pow((1 + r), num_payments) - 1) / (pow((1 + r), n) - 1);
}

// Print the details of a mortgage
void print_mortgage(mortgage* m) {
    printf("Principal: $%.2f\n", m->principal);
    printf("Interest rate: %.2f%%\n", m->interest_rate);
    printf("Term: %d years\n", m->term);
    printf("Monthly payment: $%.2f\n", m->monthly_payment);
    printf("Total interest: $%.2f\n", m->total_interest);
    printf("Balance: $%.2f\n", m->balance);
}

// Get the user input for a mortgage
void get_mortgage_input(mortgage* m) {
    printf("Enter the principal amount: ");
    scanf("%lf", &m->principal);
    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &m->interest_rate);
    printf("Enter the term (in years): ");
    scanf("%d", &m->term);
}

// Main function
int main() {
    // Create a mortgage object
    mortgage m;

    // Get the user input for the mortgage
    get_mortgage_input(&m);

    // Calculate the monthly payment, total interest, and remaining balance for the mortgage
    m.monthly_payment = calculate_monthly_payment(&m);
    m.total_interest = calculate_total_interest(&m);
    m.balance = calculate_balance(&m, 0);

    // Print the details of the mortgage
    print_mortgage(&m);

    return 0;
}