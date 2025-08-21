//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: beginner-friendly
#include <stdio.h>
#include <math.h>

// Define the structure of a mortgage
typedef struct {
    double principal;       // The amount borrowed
    double interest_rate;   // The annual interest rate (as a percentage)
    int term;            // The loan term (in years)
} Mortgage;

// Function to calculate the monthly payment of a mortgage
double calculate_monthly_payment(Mortgage mortgage) {
    double monthly_interest_rate = mortgage.interest_rate / 12 / 100;
    double n = mortgage.term * 12;  // The number of monthly payments
    double payment = (monthly_interest_rate * mortgage.principal) /
        (1 - pow(1 + monthly_interest_rate, -n));
    return payment;
}

// Function to calculate the total amount of interest paid over the life of a mortgage
double calculate_total_interest_paid(Mortgage mortgage) {
    double monthly_payment = calculate_monthly_payment(mortgage);
    double total_payments = monthly_payment * mortgage.term * 12;
    double total_interest_paid = total_payments - mortgage.principal;
    return total_interest_paid;
}

// Function to print the results of a mortgage calculation
void print_mortgage_results(Mortgage mortgage, double monthly_payment, double total_interest_paid) {
    printf("Mortgage Results:\n");
    printf("  Principal: $%.2f\n", mortgage.principal);
    printf("  Interest Rate: %.2f%%\n", mortgage.interest_rate);
    printf("  Term: %d years\n", mortgage.term);
    printf("  Monthly Payment: $%.2f\n", monthly_payment);
    printf("  Total Interest Paid: $%.2f\n", total_interest_paid);
}

// Main function
int main() {
    // Create a new mortgage
    Mortgage mortgage;

    // Get the mortgage parameters from the user
    printf("Enter the principal amount: ");
    scanf("%lf", &mortgage.principal);
    printf("Enter the annual interest rate (as a percentage): ");
    scanf("%lf", &mortgage.interest_rate);
    printf("Enter the loan term (in years): ");
    scanf("%d", &mortgage.term);

    // Calculate the monthly payment and total interest paid
    double monthly_payment = calculate_monthly_payment(mortgage);
    double total_interest_paid = calculate_total_interest_paid(mortgage);

    // Print the results
    print_mortgage_results(mortgage, monthly_payment, total_interest_paid);

    return 0;
}