//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define PRINT_FORMAT "%s\n"
#define PRINT_HEADER "Mortgage Calculator\n"
#define PRINT_FORMAT_TOTAL "%s: $%.2f\n"
#define PRINT_FORMAT_PAYMENT "%s: $%.2f\n"

// Struct for mortgage data
struct Mortgage {
    double principal;
    double interest_rate;
    double term_years;
    double monthly_payment;
    double total_interest;
};

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, double term_years) {
    double monthly_interest_rate = interest_rate / 12.0;
    double monthly_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -term_years * 12));
    return monthly_payment;
}

// Function to calculate total interest
double calculate_total_interest(double principal, double interest_rate, double term_years) {
    double monthly_interest_rate = interest_rate / 12.0;
    double total_interest = (principal * interest_rate * pow(1 + monthly_interest_rate, term_years * 12)) / 12.0;
    return total_interest;
}

// Main function
int main() {
    // Print header
    printf(PRINT_HEADER);

    // Initialize mortgage data
    struct Mortgage mortgage = { 0.0, 0.0, 0.0, 0.0, 0.0 };

    // Get mortgage data from user
    printf("Enter principal amount: ");
    scanf("%lf", &mortgage.principal);
    printf("Enter interest rate: ");
    scanf("%lf", &mortgage.interest_rate);
    printf("Enter term years: ");
    scanf("%lf", &mortgage.term_years);

    // Calculate monthly payment and total interest
    mortgage.monthly_payment = calculate_monthly_payment(mortgage.principal, mortgage.interest_rate, mortgage.term_years);
    mortgage.total_interest = calculate_total_interest(mortgage.principal, mortgage.interest_rate, mortgage.term_years);

    // Print results
    printf(PRINT_FORMAT_TOTAL, "Total interest", mortgage.total_interest);
    printf(PRINT_FORMAT_PAYMENT, "Monthly payment", mortgage.monthly_payment);

    return 0;
}