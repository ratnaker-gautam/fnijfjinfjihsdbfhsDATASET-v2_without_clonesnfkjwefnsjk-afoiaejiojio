//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <math.h>
#include <stdbool.h>

// Function prototypes
bool get_float(const char *prompt, float *value);
void calculate_mortgage(float principal, float annual_rate, int years);

int main(void) {
    float principal, annual_rate;
    int years;

    printf("Welcome to the C Mortgage Calculator!\n");
    printf("This tool will help you calculate your monthly mortgage payment.\n");

    // Get principal amount from the user
    while (!get_float("Please enter the principal amount (loan value): $", &principal)) {
        printf("Invalid input, please enter a valid number.\n");
    }

    // Get annual interest rate from the user
    while (!get_float("Please enter the annual interest rate (as a percentage): ", &annual_rate)) {
        printf("Invalid input, please enter a valid number.\n");
    }
    annual_rate /= 100; // Convert percentage to decimal

    // Get the number of years for the mortgage
    printf("Please enter the number of years for the mortgage: ");
    while (scanf("%d", &years) != 1 || years <= 0) {
        printf("Invalid input, please enter a positive integer for years: ");
        while (getchar() != '\n'); // Clear invalid input
    }

    // Call function to perform the mortgage calculations
    calculate_mortgage(principal, annual_rate, years);

    return 0; // Exit the program successfully
}

// Function to obtain a float value from user input
bool get_float(const char *prompt, float *value) {
    printf("%s", prompt);
    return scanf("%f", value) == 1; // Return true if input is successful
}

// Function to calculate the monthly mortgage payment based on the user's inputs
void calculate_mortgage(float principal, float annual_rate, int years) {
    int total_payments = years * 12; // Total number of monthly payments
    float monthly_rate = annual_rate / 12; // Monthly interest rate
    float monthly_payment;

    // Formula for monthly mortgage payment
    if (annual_rate == 0) {
        monthly_payment = principal / total_payments; // No interest case
    } else {
        monthly_payment = (principal * monthly_rate) /
                          (1 - pow(1 + monthly_rate, -total_payments)); // Standard mortgage formula
    }

    // Output the results
    printf("\n--- Mortgage Payment Summary ---\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annual_rate * 100);
    printf("Number of Years: %d\n", years);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    printf("Total Payment over %d years: $%.2f\n", years, monthly_payment * total_payments);
    printf("Total Interest Paid: $%.2f\n", (monthly_payment * total_payments) - principal);
    printf("----------------------------------\n");
}