//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int term) {
    double payment = (principal * interest_rate / 12) / (1 - pow(1 + interest_rate / 12, -term * 12));
    return payment;
}

// Function to calculate total interest paid
double calculate_total_interest(double principal, double interest_rate, int term) {
    double payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_interest = (payment * term * 12) - principal;
    return total_interest;
}

// Function to calculate amortization schedule
void calculate_amortization_schedule(double principal, double interest_rate, int term) {
    double payment = calculate_monthly_payment(principal, interest_rate, term);
    double total_interest = calculate_total_interest(principal, interest_rate, term);
    double balance = principal;

    printf("Amortization Schedule:\n");
    printf("Payment\tBalance\n");

    for (int i = 0; i < term * 12; i++) {
        double payment_interest = payment - (payment - balance * interest_rate / 12);
        double payment_principal = payment - payment_interest;
        balance -= payment_principal;

        printf("%10.2f\t%10.2f\n", payment_principal + payment_interest, balance);
    }

    printf("\nTotal Interest Paid: $%10.2f\n", total_interest);
}

int main() {
    double principal;
    double interest_rate;
    int term;

    printf("Welcome to the Mortgage Calculator!\n\n");

    // Get user input for principal, interest rate, and term
    printf("Please enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Please enter the interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Please enter the term in years: ");
    scanf("%d", &term);

    // Calculate monthly payment
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);

    // Print results
    printf("\nYour monthly payment is: $%10.2f\n", monthly_payment);
    printf("Total amount paid over the term: $%10.2f\n", (monthly_payment * term * 12) - principal);

    // Calculate amortization schedule
    calculate_amortization_schedule(principal, interest_rate, term);

    return 0;
}