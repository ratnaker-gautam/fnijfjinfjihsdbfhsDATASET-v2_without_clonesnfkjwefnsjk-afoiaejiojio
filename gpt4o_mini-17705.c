//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: careful
#include <stdio.h>
#include <math.h>

void clear_input_buffer() {
    while (getchar() != '\n'); // Clear the input buffer
}

double calculate_monthly_payment(double principal, double annual_interest_rate, int years) {
    double monthly_interest_rate = annual_interest_rate / 100 / 12;
    int number_of_payments = years * 12;
    double monthly_payment;

    // Formula to calculate monthly payment
    monthly_payment = (monthly_interest_rate * principal) / (1 - pow(1 + monthly_interest_rate, -number_of_payments));

    return monthly_payment;
}

int main() {
    double principal, annual_interest_rate, monthly_payment;
    int years;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Enter the principal amount (loan amount): ");
    while (scanf("%lf", &principal) != 1 || principal <= 0) {
        printf("Invalid input! Please enter a positive number for the principal amount: ");
        clear_input_buffer();
    }

    printf("Enter the annual interest rate (in percentage): ");
    while (scanf("%lf", &annual_interest_rate) != 1 || annual_interest_rate <= 0) {
        printf("Invalid input! Please enter a positive number for the annual interest rate: ");
        clear_input_buffer();
    }

    printf("Enter the number of years for repayment: ");
    while (scanf("%d", &years) != 1 || years <= 0) {
        printf("Invalid input! Please enter a positive integer for the number of years: ");
        clear_input_buffer();
    }

    monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, years);

    printf("\n--- Mortgage Payment Details ---\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annual_interest_rate);
    printf("Loan Term: %d years\n", years);
    printf("Monthly Payment: $%.2f\n", monthly_payment);

    return 0;
}