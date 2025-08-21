//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculate_monthly_payment(double loan_amount, double interest_rate, int term_in_months) {
    double monthly_rate = interest_rate / (12 * 100);
    double numerator = pow((1 + monthly_rate), term_in_months) - 1;
    double denominator = (monthly_rate * term_in_months);
    return (loan_amount * monthly_rate * numerator) / denominator;
}

// Function to calculate total interest paid
double calculate_total_interest_paid(double loan_amount, double interest_rate, int term_in_months) {
    double monthly_rate = interest_rate / (12 * 100);
    double numerator = pow((1 + monthly_rate), term_in_months) - 1;
    double denominator = (monthly_rate * term_in_months);
    return (loan_amount * numerator * monthly_rate) / denominator;
}

// Function to calculate amortization schedule
void calculate_amortization_schedule(double loan_amount, double interest_rate, int term_in_months) {
    double monthly_rate = interest_rate / (12 * 100);
    double numerator = pow((1 + monthly_rate), term_in_months) - 1;
    double denominator = (monthly_rate * term_in_months);
    double monthly_payment = (loan_amount * monthly_rate * numerator) / denominator;

    printf("Amortization Schedule:\n");
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Interest Paid: $%.2f\n", calculate_total_interest_paid(loan_amount, interest_rate, term_in_months));

    double balance = loan_amount;
    for (int i = 1; i <= term_in_months; i++) {
        double principal = monthly_payment - (balance * monthly_rate);
        balance -= principal;
        printf("%d: $%.2f (principal: $%.2f, balance: $%.2f)\n", i, monthly_payment, principal, balance);
    }
}

int main() {
    double loan_amount, interest_rate, term_in_months;

    printf("Enter loan amount: ");
    scanf("%lf", &loan_amount);

    printf("Enter interest rate (in percentage): ");
    scanf("%lf", &interest_rate);

    printf("Enter term in months: ");
    scanf("%d", &term_in_months);

    calculate_amortization_schedule(loan_amount, interest_rate, term_in_months);

    return 0;
}