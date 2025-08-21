//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int term) {
    double monthly_interest_rate = interest_rate / 1200.0;
    int num_months = term * 12;
    double payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -num_months));
    return payment;
}

int main() {
    double principal, interest_rate, down_payment, term;
    printf("Enter principal amount: ");
    scanf("%lf", &principal);
    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);
    printf("Enter down payment: ");
    scanf("%lf", &down_payment);
    printf("Enter term in years: ");
    scanf("%d", &term);

    // Calculate monthly payment
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);

    // Calculate total payment
    double total_payment = monthly_payment * term * 12;

    // Calculate total interest
    double total_interest = total_payment - principal;

    // Calculate monthly interest
    double monthly_interest = monthly_payment - (principal / term) * (1 + interest_rate / 1200.0);

    // Calculate remaining principal after down payment
    double remaining_principal = principal - down_payment;

    // Calculate number of months
    int num_months = term * 12;

    // Calculate amortization schedule
    printf("\nAmortization Schedule:\n");
    printf("Month\tPayment\tInterest\tPrincipal\tRemaining Principal\n");
    for (int i = 1; i <= num_months; i++) {
        double payment = monthly_payment - i * monthly_interest;
        double interest = payment - (remaining_principal / num_months);
        double principal_payment = payment - interest;
        remaining_principal -= principal_payment;
        printf("%d\t%.2f\t%.2f\t%.2f\t%.2f\n", i, payment, interest, principal_payment, remaining_principal);
    }

    // Print summary
    printf("\nSummary:\n");
    printf("Total Payment: $%.2f\n", total_payment);
    printf("Total Interest: $%.2f\n", total_interest);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Monthly Interest: $%.2f\n", monthly_interest);
    printf("Down Payment: $%.2f\n", down_payment);
    printf("Remaining Principal: $%.2f\n", remaining_principal);

    return 0;
}