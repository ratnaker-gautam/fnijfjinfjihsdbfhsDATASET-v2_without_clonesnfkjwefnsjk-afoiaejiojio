//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: safe
#include <stdio.h>
    #include <stdlib.h>
    #include <math.h>

    // Define constants
    const double MIN_PRINCIPAL = 1000.0;
    const double MIN_INTEREST_RATE = 0.01;
    const double MAX_TERM = 30;

    // Define structs
    typedef struct {
        double principal;
        double interest_rate;
        double term;
        double monthly_payment;
    } Mortgage;

    // Define functions
    double calculate_monthly_payment(double principal, double interest_rate, double term);
    double calculate_total_interest(double principal, double interest_rate, double term);

    // Main function
    int main(void) {
        // Initialize variables
        double principal = 0.0;
        double interest_rate = 0.0;
        double term = 0.0;

        // Ask for user input
        printf("Enter the principal amount: ");
        scanf("%lf", &principal);
        printf("Enter the interest rate: ");
        scanf("%lf", &interest_rate);
        printf("Enter the term (in years): ");
        scanf("%lf", &term);

        // Check for valid input
        if (principal < MIN_PRINCIPAL || interest_rate < MIN_INTEREST_RATE || term > MAX_TERM) {
            printf("Invalid input\n");
            return 1;
        }

        // Calculate monthly payment and total interest
        double monthly_payment = calculate_monthly_payment(principal, interest_rate, term);
        double total_interest = calculate_total_interest(principal, interest_rate, term);

        // Print results
        printf("Monthly payment: %.2lf\n", monthly_payment);
        printf("Total interest: %.2lf\n", total_interest);

        return 0;
    }

    // Function to calculate monthly payment
    double calculate_monthly_payment(double principal, double interest_rate, double term) {
        return principal * (interest_rate / 12) / (1 - pow(1 + interest_rate / 12, -term * 12));
    }

    // Function to calculate total interest
    double calculate_total_interest(double principal, double interest_rate, double term) {
        return calculate_monthly_payment(principal, interest_rate, term) * term * 12 - principal;
    }