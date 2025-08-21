//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the constants used in the program
#define MONTHS_IN_YEAR 12

// Define the structure used to store the mortgage information
typedef struct {
    double principal;        // The amount of the loan
    double interest_rate;   // The annual interest rate (as a percentage)
    int term;              // The length of the loan in years
    double monthly_payment; // The monthly payment amount
} Mortgage;

// Declare the functions used in the program
double calculate_monthly_payment(Mortgage mortgage);
void print_mortgage_summary(Mortgage mortgage);

// The main function of the program
int main() {
    // Create a Mortgage struct to store the mortgage information
    Mortgage mortgage;

    // Prompt the user for the mortgage information
    printf("Enter the loan amount: ");
    scanf("%lf", &mortgage.principal);

    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", &mortgage.interest_rate);

    printf("Enter the loan term in years: ");
    scanf("%d", &mortgage.term);

    // Calculate the monthly payment amount
    mortgage.monthly_payment = calculate_monthly_payment(mortgage);

    // Print a summary of the mortgage information
    print_mortgage_summary(mortgage);

    return 0;
}

// Calculate the monthly payment amount
double calculate_monthly_payment(Mortgage mortgage) {
    // Convert the annual interest rate to a monthly interest rate
    double monthly_interest_rate = mortgage.interest_rate / 100.0 / MONTHS_IN_YEAR;

    // Calculate the monthly payment amount
    double monthly_payment = mortgage.principal * monthly_interest_rate / (1 - pow(1 + monthly_interest_rate, -mortgage.term * MONTHS_IN_YEAR));

    return monthly_payment;
}

// Print a summary of the mortgage information
void print_mortgage_summary(Mortgage mortgage) {
    // Print the mortgage information
    printf("\nMortgage Summary\n");
    printf("-------------------------\n");
    printf("Loan Amount: $%.2f\n", mortgage.principal);
    printf("Annual Interest Rate: %.2f%%\n", mortgage.interest_rate);
    printf("Loan Term: %d years\n", mortgage.term);
    printf("Monthly Payment: $%.2f\n", mortgage.monthly_payment);
}