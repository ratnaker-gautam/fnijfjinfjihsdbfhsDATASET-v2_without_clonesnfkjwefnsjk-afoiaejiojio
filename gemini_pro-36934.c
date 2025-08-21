//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    // Declare variables
    double principal, interest_rate, years, monthly_payment;

    // Get user input
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);
    printf("Enter the interest rate (%%): ");
    scanf("%lf", &interest_rate);
    printf("Enter the number of years: ");
    scanf("%lf", &years);

    // Calculate the monthly payment
    interest_rate /= 1200;  // Convert to monthly interest rate
    years *= 12;           // Convert to number of months
    monthly_payment = (interest_rate * principal) / (1 - pow(1 + interest_rate, -years));

    // Print the results
    printf("\nThe monthly payment is: $%.2f\n", monthly_payment);

    // Calculate the total interest paid
    double total_interest_paid = (monthly_payment * years) - principal;

    // Print the total interest paid
    printf("The total interest paid is: $%.2f\n", total_interest_paid);

    // Calculate the amortization schedule
    printf("\nAmortization Schedule:\n");
    printf("%-10s%-10s%-10s%-10s\n", "Month", "Payment", "Interest", "Principal");
    double remaining_balance = principal;
    for (int i = 1; i <= years; i++) {
        // Calculate the interest paid this month
        double interest_paid = remaining_balance * interest_rate;

        // Calculate the principal paid this month
        double principal_paid = monthly_payment - interest_paid;

        // Calculate the remaining balance
        remaining_balance -= principal_paid;

        // Print the amortization schedule
        printf("%-10d%-10.2f%-10.2f%-10.2f\n", i, monthly_payment, interest_paid, principal_paid);
    }

    return 0;
}