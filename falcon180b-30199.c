//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int term) {
    double monthly_rate = interest_rate / 1200; // Convert annual interest rate to monthly rate
    double num_months = term * 12; // Convert term to number of months
    return (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
}

// Function to calculate total interest paid
double calculate_total_interest(double principal, double interest_rate, int term) {
    double monthly_rate = interest_rate / 1200; // Convert annual interest rate to monthly rate
    double num_months = term * 12; // Convert term to number of months
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_interest = (monthly_payment * num_months) - principal;
    return total_interest;
}

// Function to calculate amortization schedule
void calculate_amortization_schedule(double principal, double interest_rate, int term) {
    double monthly_rate = interest_rate / 1200; // Convert annual interest rate to monthly rate
    double num_months = term * 12; // Convert term to number of months
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_interest = calculate_total_interest(principal, interest_rate, term);

    printf("\nAmortization Schedule:\n");
    printf("Month\tPayment\tPrincipal\tInterest\tBalance\n");
    int month = 1;
    double balance = principal;
    while (balance > 0) {
        double principal_payment = monthly_payment - balance * monthly_rate;
        double interest_payment = balance * monthly_rate;
        double new_balance = balance - principal_payment;
        printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", month, monthly_payment, principal_payment, interest_payment, new_balance);
        balance = new_balance;
        month++;
    }
    printf("\nTotal Interest Paid: %.2f\n", total_interest);
}

// Main function
int main() {
    double principal, interest_rate, term;
    printf("Enter principal amount: ");
    scanf("%lf", &principal);
    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);
    printf("Enter term in years: ");
    scanf("%d", &term);

    calculate_amortization_schedule(principal, interest_rate, term);

    return 0;
}