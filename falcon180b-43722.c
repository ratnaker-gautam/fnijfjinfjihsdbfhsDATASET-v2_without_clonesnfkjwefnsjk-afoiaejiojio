//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: future-proof
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

// Struct to hold mortgage information
typedef struct {
    double principal;
    double interest_rate;
    double term;
    double monthly_payment;
} Mortgage;

// Function to calculate mortgage payment
Mortgage calculate_mortgage(double principal, double interest_rate, double term) {
    // Calculate number of monthly payments
    int num_payments = term * 12;

    // Calculate monthly interest rate
    double monthly_interest_rate = interest_rate / 12;

    // Calculate mortgage payment
    double mortgage_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -num_payments));

    Mortgage mortgage;
    mortgage.principal = principal;
    mortgage.interest_rate = interest_rate;
    mortgage.term = term;
    mortgage.monthly_payment = mortgage_payment;

    return mortgage;
}

// Main function
int main() {
    double principal, interest_rate, term;

    // Get user input for mortgage information
    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &interest_rate);

    printf("Enter term in years: ");
    scanf("%lf", &term);

    // Calculate mortgage and display results
    Mortgage mortgage = calculate_mortgage(principal, interest_rate, term);

    printf("\nMortgage Information:\n");
    printf("Principal: $%.2lf\n", mortgage.principal);
    printf("Interest Rate: %.2lf%%\n", mortgage.interest_rate * 100);
    printf("Term: %d years\n", mortgage.term);
    printf("Monthly Payment: $%.2lf\n", mortgage.monthly_payment);

    return 0;
}