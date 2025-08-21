//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define constants
#define MONTHS_PER_YEAR 12
#define PERCENTAGE_AS_DECIMAL 100.0

// Define data structures
typedef struct {
    double principal;
    double interest_rate;
    int term_in_years;
} Mortgage;

// Define function prototypes
double calculate_monthly_payment(Mortgage mortgage);
void print_mortgage_summary(Mortgage mortgage, double monthly_payment);

int main() {
    // Welcome the user
    printf("Welcome to the Mortgage Calculator!\n\n");

    // Get user input
    Mortgage mortgage;
    printf("Enter the principal amount: ");
    scanf("%lf", &mortgage.principal);
    printf("Enter the interest rate (as a percentage): ");
    scanf("%lf", &mortgage.interest_rate);
    printf("Enter the term in years: ");
    scanf("%d", &mortgage.term_in_years);

    // Calculate the monthly payment
    double monthly_payment = calculate_monthly_payment(mortgage);

    // Print the mortgage summary
    print_mortgage_summary(mortgage, monthly_payment);

    return 0;
}

// Calculate the monthly payment
double calculate_monthly_payment(Mortgage mortgage) {
    // Convert the interest rate to a decimal
    double interest_rate_as_decimal = mortgage.interest_rate / PERCENTAGE_AS_DECIMAL;

    // Calculate the monthly interest rate
    double monthly_interest_rate = interest_rate_as_decimal / MONTHS_PER_YEAR;

    // Calculate the number of months in the term
    int number_of_months = mortgage.term_in_years * MONTHS_PER_YEAR;

    // Calculate the monthly payment
    double monthly_payment = (mortgage.principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -number_of_months));

    return monthly_payment;
}

// Print the mortgage summary
void print_mortgage_summary(Mortgage mortgage, double monthly_payment) {
    // Print the mortgage information
    printf("\nMortgage Summary:\n");
    printf("Principal: $%.2f\n", mortgage.principal);
    printf("Interest rate: %.2f%%\n", mortgage.interest_rate);
    printf("Term: %d years\n", mortgage.term_in_years);

    // Print the monthly payment
    printf("Monthly payment: $%.2f\n", monthly_payment);
}