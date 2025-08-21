//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

// Define the futuristic mortgage calculator structure
typedef struct {
    double principal;      // Principal amount
    double annual_rate;    // Annual interest rate
    int years;            // Duration in years
    double monthly_payment; // Monthly payment
    double total_payment;   // Total payment
    double total_interest;  // Total interest paid
} Mortgage;

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double annual_rate, int years) {
    double monthly_rate = (annual_rate / 100) / 12; // Convert annual rate to monthly
    int number_of_payments = years * 12; // Total number of payments
    return (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -number_of_payments));
}

// Function to compute total payment and total interest
void compute_total_payment_and_interest(Mortgage* mortgage) {
    int number_of_payments = mortgage->years * 12;
    mortgage->total_payment = mortgage->monthly_payment * number_of_payments;
    mortgage->total_interest = mortgage->total_payment - mortgage->principal;
}

// Function to format currency output
void display_currency(double amount) {
    printf("$%.2f\n", amount);
}

// Display the mortgage summary in futuristic format
void display_mortgage_summary(Mortgage* mortgage) {
    printf("=====  MORTGAGE CALCULATOR  =====\n");
    printf("Principal Amount: ");
    display_currency(mortgage->principal);
    printf("Annual Interest Rate: %.2f%%\n", mortgage->annual_rate);
    printf("Duration: %d years\n", mortgage->years);
    printf("Monthly Payment: ");
    display_currency(mortgage->monthly_payment);
    printf("Total Payment: ");
    display_currency(mortgage->total_payment);
    printf("Total Interest Paid: ");
    display_currency(mortgage->total_interest);
    printf("=====================================\n");
}

int main() {
    Mortgage mortgage;
    char buffer[100];

    printf("Welcome to the UBIQUITOUS MORTGAGE CALCULATOR 2099\n");
    printf("==================================================\n");

    // Get the principal amount
    printf("Enter the principal amount (loan amount): ");
    fgets(buffer, sizeof(buffer), stdin);
    mortgage.principal = atof(buffer);

    // Get the annual interest rate
    printf("Enter the annual interest rate (in percentage): ");
    fgets(buffer, sizeof(buffer), stdin);
    mortgage.annual_rate = atof(buffer);

    // Get the duration in years
    printf("Enter the duration of the loan in years: ");
    fgets(buffer, sizeof(buffer), stdin);
    mortgage.years = atoi(buffer);

    // Calculate monthly payment
    mortgage.monthly_payment = calculate_monthly_payment(mortgage.principal, mortgage.annual_rate, mortgage.years);

    // Compute total payment and interest
    compute_total_payment_and_interest(&mortgage);

    // Display the mortgage summary
    display_mortgage_summary(&mortgage);

    // Continue with futuristic features
    char continue_program[3];
    printf("Would you like to calculate another mortgage? (yes/no): ");
    fgets(continue_program, sizeof(continue_program), stdin);
    
    while (strcasecmp(continue_program, "yes\n") == 0) {
        printf("Enter the principal amount (loan amount): ");
        fgets(buffer, sizeof(buffer), stdin);
        mortgage.principal = atof(buffer);

        printf("Enter the annual interest rate (in percentage): ");
        fgets(buffer, sizeof(buffer), stdin);
        mortgage.annual_rate = atof(buffer);

        printf("Enter the duration of the loan in years: ");
        fgets(buffer, sizeof(buffer), stdin);
        mortgage.years = atoi(buffer);

        // Calculate monthly payment
        mortgage.monthly_payment = calculate_monthly_payment(mortgage.principal, mortgage.annual_rate, mortgage.years);
        // Compute total payment and interest
        compute_total_payment_and_interest(&mortgage);
        // Display the mortgage summary
        display_mortgage_summary(&mortgage);
        
        printf("Would you like to calculate another mortgage? (yes/no): ");
        fgets(continue_program, sizeof(continue_program), stdin);
    }

    printf("Thank you for using the UBIQUITOUS MORTGAGE CALCULATOR 2099. Goodbye!\n");
    return 0;
}