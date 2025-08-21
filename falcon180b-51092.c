//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int term_in_years) {
    double monthly_interest_rate = interest_rate / 1200;
    int number_of_months = term_in_years * 12;
    double monthly_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -number_of_months));
    return monthly_payment;
}

// Function to calculate total interest paid
double calculate_total_interest_paid(double principal, double interest_rate, int term_in_years) {
    double monthly_interest_rate = interest_rate / 1200;
    int number_of_months = term_in_years * 12;
    double monthly_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -number_of_months));
    double total_interest_paid = (monthly_payment * number_of_months) - principal;
    return total_interest_paid;
}

// Function to print results
void print_results(double principal, double interest_rate, int term_in_years, double monthly_payment, double total_interest_paid) {
    printf("Principal: $%.2f\n", principal);
    printf("Interest rate: %.2f%%\n", interest_rate * 100);
    printf("Term in years: %d\n", term_in_years);
    printf("Monthly payment: $%.2f\n", monthly_payment);
    printf("Total interest paid: $%.2f\n", total_interest_paid);
}

int main() {
    double principal, interest_rate, monthly_payment, total_interest_paid;
    int term_in_years;

    // Get user input
    printf("Enter principal: $");
    scanf("%lf", &principal);
    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);
    printf("Enter term in years: ");
    scanf("%d", &term_in_years);

    // Calculate monthly payment and total interest paid
    monthly_payment = calculate_monthly_payment(principal, interest_rate, term_in_years);
    total_interest_paid = calculate_total_interest_paid(principal, interest_rate, term_in_years);

    // Print results
    print_results(principal, interest_rate, term_in_years, monthly_payment, total_interest_paid);

    return 0;
}