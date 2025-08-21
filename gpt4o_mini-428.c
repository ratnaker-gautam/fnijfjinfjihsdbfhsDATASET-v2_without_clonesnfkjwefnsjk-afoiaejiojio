//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

// Function declarations
bool validate_input(double value);
double calculate_monthly_payment(double principal, double annual_interest_rate, int years);
void clear_input_buffer();
void get_input(double *principal, double *annual_interest_rate, int *years);

// Main function
int main() {
    double principal = 0.0, annual_interest_rate = 0.0;
    int years = 0;

    // Get user input
    get_input(&principal, &annual_interest_rate, &years);

    // Calculate monthly payment
    double monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, years);
    
    // Output the result
    printf("Your monthly payment is: %.2f\n", monthly_payment);
    return 0;
}

// Function to validate input
bool validate_input(double value) {
    return value > 0;
}

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double annual_interest_rate, int years) {
    double monthly_interest_rate = annual_interest_rate / 100 / 12;
    int total_months = years * 12;

    return (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -total_months));
}

// Function to clear the input buffer
void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// Function to get user input
void get_input(double *principal, double *annual_interest_rate, int *years) {
    while (true) {
        printf("Enter the principal amount (e.g., 250000): ");
        if (scanf("%lf", principal) != 1 || !validate_input(*principal)) {
            printf("Invalid principal amount. Please try again.\n");
            clear_input_buffer();
            continue;
        }
        break;
    }

    while (true) {
        printf("Enter the annual interest rate (e.g., 3.75 for 3.75%%): ");
        if (scanf("%lf", annual_interest_rate) != 1 || !validate_input(*annual_interest_rate)) {
            printf("Invalid annual interest rate. Please try again.\n");
            clear_input_buffer();
            continue;
        }
        break;
    }

    while (true) {
        printf("Enter the number of years (e.g., 30): ");
        if (scanf("%d", years) != 1 || *years <= 0) {
            printf("Invalid number of years. Please try again.\n");
            clear_input_buffer();
            continue;
        }
        break;
    }
}