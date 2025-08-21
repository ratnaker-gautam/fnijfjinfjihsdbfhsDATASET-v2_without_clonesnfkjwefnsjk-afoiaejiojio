//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <math.h>

void clear_input_buffer() {
    while(getchar() != '\n');
}

int main() {
    double principal, annual_rate, monthly_rate, num_payments;
    int years;

    printf("Welcome to the C Mortgage Calculator!\n\n");

    // Get input for principal
    printf("Enter the principal amount (loan amount): $");
    while(scanf("%lf", &principal) != 1 || principal <= 0) {
        printf("Please enter a valid principal amount: $");
        clear_input_buffer();
    }

    // Get input for annual interest rate
    printf("Enter the annual interest rate (in percentage): ");
    while(scanf("%lf", &annual_rate) != 1 || annual_rate < 0) {
        printf("Please enter a valid annual interest rate: ");
        clear_input_buffer();
    }
    monthly_rate = (annual_rate / 100) / 12; // Convert annual rate to monthly rate

    // Get input for loan term
    printf("Enter the term of the loan in years: ");
    while(scanf("%d", &years) != 1 || years <= 0) {
        printf("Please enter a valid number of years: ");
        clear_input_buffer();
    }
    num_payments = years * 12; // Total number of payments

    // Calculate the monthly payment using the formula
    double monthly_payment = 0;
    if (monthly_rate == 0) { // Handle zero interest case
        monthly_payment = principal / num_payments;
    } else {
        monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_payments));
    }

    // Output the results
    printf("\nCalculating...\n");
    printf("Principal: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annual_rate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    
    // Summary
    printf("\nSummary:\n");
    printf("You will pay a total of $%.2f over the term of the loan.\n", monthly_payment * num_payments);
    double total_interest = (monthly_payment * num_payments) - principal;
    printf("Total interest paid: $%.2f\n", total_interest);

    printf("\nThank you for using the C Mortgage Calculator!\n");
    return 0;
}