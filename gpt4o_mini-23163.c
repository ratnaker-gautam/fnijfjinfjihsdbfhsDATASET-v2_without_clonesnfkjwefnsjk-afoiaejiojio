//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

#define MAX_LENGTH 256

// Function to validate if input is a valid number
int is_valid_number(const char *input) {
    int has_decimal = 0;
    if (input[0] == '\0') return 0; // Check for empty input
    for (int i = 0; input[i] != '\0'; i++) {
        if (!isdigit(input[i]) && input[i] != '.') {
            return 0; // Invalid character
        }
        if (input[i] == '.') {
            if (has_decimal) return 0; // Only one decimal point allowed
            has_decimal = 1;
        }
    }
    return 1;
}

// Function to get a valid number from the user
double get_valid_input(const char *prompt) {
    char input[MAX_LENGTH];
    double value;

    while (1) {
        printf("%s", prompt);
        if (fgets(input, sizeof(input), stdin) != NULL) {
            // Removing newline character, if any
            input[strcspn(input, "\n")] = 0;

            if (is_valid_number(input)) {
                value = atof(input);
                if (value >= 0) return value;
                else printf("Please enter a positive number.\n");
            } else {
                printf("Invalid input. Please enter a valid number.\n");
            }
        } else {
            printf("Error reading input. Please try again.\n");
        }
    }
}

// Function to calculate the monthly mortgage payment
double calculate_mortgage(double principal, double annual_rate, int term_years) {
    double monthly_rate = annual_rate / 100 / 12;
    int total_payments = term_years * 12;

    if (annual_rate == 0) {
        return principal / total_payments; // Handling zero interest case
    }

    double monthly_payment = (principal * monthly_rate) /
                             (1 - pow(1 + monthly_rate, -total_payments));
    return monthly_payment;
}

int main() {
    double principal, annual_rate;
    int term_years;

    printf("Welcome to the Secure Mortgage Calculator!\n");

    // Get user input
    principal = get_valid_input("Enter the loan amount (principal): ");
    annual_rate = get_valid_input("Enter the annual interest rate (in percentage): ");
    term_years = (int)get_valid_input("Enter the loan term (in years): ");

    // Calculate monthly mortgage payment
    double monthly_payment = calculate_mortgage(principal, annual_rate, term_years);

    // Display the results
    printf("\n--- Mortgage Payment Details ---\n");
    printf("Loan Amount: $%.2f\n", principal);
    printf("Annual Interest Rate: %.2f%%\n", annual_rate);
    printf("Loan Term: %d years\n", term_years);
    printf("Monthly Payment: $%.2f\n", monthly_payment);
    
    printf("\nThank you for using the Secure Mortgage Calculator! Goodbye!\n");

    return 0;
}