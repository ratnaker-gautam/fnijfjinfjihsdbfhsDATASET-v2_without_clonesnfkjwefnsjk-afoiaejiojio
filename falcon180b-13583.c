//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define a structure to store mortgage information
typedef struct {
    double principal;
    double interest_rate;
    int term_in_years;
} mortgage_t;

// Function to calculate monthly payment
double calculate_monthly_payment(mortgage_t mortgage) {
    double monthly_payment;
    double interest_rate_monthly = mortgage.interest_rate / 1200; // Convert annual interest rate to monthly rate
    double term_in_months = mortgage.term_in_years * 12; // Convert term in years to term in months
    double denominator = pow(1 + (interest_rate_monthly / 100), term_in_months) - 1;
    monthly_payment = (mortgage.principal * interest_rate_monthly * denominator) / (denominator - 1);
    return monthly_payment;
}

// Function to calculate total interest paid over the term of the mortgage
double calculate_total_interest(mortgage_t mortgage) {
    double monthly_payment = calculate_monthly_payment(mortgage);
    double term_in_months = mortgage.term_in_years * 12;
    double total_interest = (monthly_payment * term_in_months) - mortgage.principal;
    return total_interest;
}

// Function to print mortgage summary
void print_mortgage_summary(mortgage_t mortgage) {
    double monthly_payment = calculate_monthly_payment(mortgage);
    double total_interest = calculate_total_interest(mortgage);
    printf("Mortgage Summary:\n");
    printf("Principal: $%.2f\n", mortgage.principal);
    printf("Interest Rate: %.2f%%\n", mortgage.interest_rate);
    printf("Term: %d years\n", mortgage.term_in_years);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Interest Paid: $%.2f\n", total_interest);
}

int main() {
    mortgage_t mortgage;
    printf("Enter Principal: ");
    scanf("%lf", &mortgage.principal);
    printf("Enter Interest Rate: ");
    scanf("%lf", &mortgage.interest_rate);
    printf("Enter Term in Years: ");
    scanf("%d", &mortgage.term_in_years);
    print_mortgage_summary(mortgage);
    return 0;
}