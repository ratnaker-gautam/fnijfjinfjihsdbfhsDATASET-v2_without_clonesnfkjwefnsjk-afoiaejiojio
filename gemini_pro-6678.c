//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Calculate the monthly payment for a loan
double calculate_mortgage(double principal, double interest_rate, int num_years) {
    double monthly_rate = interest_rate / 12;
    int num_months = num_years * 12;
    double payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_months));
    return payment;
}

// Calculate the total cost of a loan
double calculate_total_cost(double principal, double interest_rate, int num_years) {
    double monthly_payment = calculate_mortgage(principal, interest_rate, num_years);
    double total_cost = monthly_payment * num_years * 12;
    return total_cost;
}

// Calculate the amount of interest paid on a loan
double calculate_interest_paid(double principal, double interest_rate, int num_years) {
    double total_cost = calculate_total_cost(principal, interest_rate, num_years);
    double interest_paid = total_cost - principal;
    return interest_paid;
}

// Print a table of loan information
void print_loan_info(double principal, double interest_rate, int num_years) {
    double monthly_payment = calculate_mortgage(principal, interest_rate, num_years);
    double total_cost = calculate_total_cost(principal, interest_rate, num_years);
    double interest_paid = calculate_interest_paid(principal, interest_rate, num_years);
    printf("Loan Information:\n");
    printf("Principal: $%.2f\n", principal);
    printf("Interest Rate: %.2f%%\n", interest_rate * 100);
    printf("Loan Term: %d years\n", num_years);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Cost: $%.2f\n", total_cost);
    printf("Interest Paid: $%.2f\n", interest_paid);
}

// Get user input for loan information
void get_loan_info(double *principal, double *interest_rate, int *num_years) {
    printf("Enter the loan principal: $");
    scanf("%lf", principal);
    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", interest_rate);
    printf("Enter the loan term (in years): ");
    scanf("%d", num_years);
}

int main() {
    double principal, interest_rate;
    int num_years;

    get_loan_info(&principal, &interest_rate, &num_years);
    print_loan_info(principal, interest_rate, num_years);

    return 0;
}