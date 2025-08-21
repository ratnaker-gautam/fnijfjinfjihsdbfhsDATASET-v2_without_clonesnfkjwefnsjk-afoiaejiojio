//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the Mortgage Structure
typedef struct mortgage {
    float principal;     // Principal Amount
    float annual_interest_rate; // Annual Interest Rate
    int loan_term;      // Loan Term in Years
    int num_payments;   // Number of Payments
    float monthly_interest_rate; // Monthly Interest Rate
    float monthly_payment; // Monthly Payment
} mortgage;

// Function to Calculate Monthly Payment
float calculate_monthly_payment(mortgage *mortgage) {
    mortgage->monthly_interest_rate = mortgage->annual_interest_rate / 12.0;
    mortgage->num_payments = mortgage->loan_term * 12;
    mortgage->monthly_payment = pow(1 + mortgage->monthly_interest_rate, mortgage->num_payments) * mortgage->principal * mortgage->monthly_interest_rate / (pow(1 + mortgage->monthly_interest_rate, mortgage->num_payments) - 1);
    return mortgage->monthly_payment;
}

// Function to Display Mortgage Details
void display_mortgage_details(mortgage mortgage) {
    printf("\nMortgage Details:\n");
    printf("Principal Amount: $%.2f\n", mortgage.principal);
    printf("Annual Interest Rate: %.2f%%\n", mortgage.annual_interest_rate);
    printf("Loan Term: %d Years\n", mortgage.loan_term);
    printf("Monthly Payment: $%.2f\n", mortgage.monthly_payment);
}

int main() {
    mortgage my_mortgage;
    float input_principal, input_annual_interest_rate;
    int input_loan_term;

    printf("Enter Principal Amount: $");
    scanf("%f", &input_principal);
    my_mortgage.principal = input_principal;

    printf("Enter Annual Interest Rate: %%");
    scanf("%f", &input_annual_interest_rate);
    my_mortgage.annual_interest_rate = input_annual_interest_rate;

    printf("Enter Loan Term: %d Years\n", &input_loan_term);
    my_mortgage.loan_term = input_loan_term;

    calculate_monthly_payment(&my_mortgage);
    display_mortgage_details(my_mortgage);

    return 0;
}