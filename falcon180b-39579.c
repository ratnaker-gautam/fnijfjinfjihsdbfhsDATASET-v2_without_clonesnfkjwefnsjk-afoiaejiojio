//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, double term) {
    double payment = (principal * interest_rate) / (1 - pow(1 + interest_rate, -term));
    return payment;
}

// Function to calculate total interest paid
double calculate_total_interest(double principal, double interest_rate, double term) {
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_interest = (monthly_payment * term) - principal;
    return total_interest;
}

// Function to calculate amortization schedule
void calculate_amortization_schedule(double principal, double interest_rate, double term, int num_months) {
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_interest = calculate_total_interest(principal, interest_rate, term);
    double balance = principal;
    printf("Amortization Schedule\n");
    printf("Month\tPayment\tInterest\tPrincipal\tBalance\n");
    for (int i = 1; i <= num_months; i++) {
        double interest = balance * (interest_rate / 12);
        double principal_payment = monthly_payment - interest;
        balance -= principal_payment;
        printf("%d\t\t%.2f\t\t%.2f\t\t%.2f\t\t%.2f\n", i, monthly_payment, interest, principal_payment, balance);
    }
    printf("\nTotal Interest Paid: %.2f\n", total_interest);
}

int main() {
    double principal, interest_rate, term;
    int num_months;

    // Prompt user for input
    printf("Enter principal amount: ");
    scanf("%lf", &principal);
    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);
    printf("Enter term in years: ");
    scanf("%d", &term);
    printf("Enter number of months to calculate: ");
    scanf("%d", &num_months);

    // Calculate monthly payment
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
    printf("\nMonthly Payment: %.2f\n", monthly_payment);

    // Calculate total interest paid
    double total_interest = calculate_total_interest(principal, interest_rate, term);
    printf("Total Interest Paid: %.2f\n", total_interest);

    // Calculate amortization schedule
    calculate_amortization_schedule(principal, interest_rate, term, num_months);

    return 0;
}