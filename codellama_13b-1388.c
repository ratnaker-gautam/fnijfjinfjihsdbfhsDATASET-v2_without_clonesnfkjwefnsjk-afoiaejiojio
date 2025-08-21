//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: distributed
// Distributed Mortgage Calculator

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Structures for mortgage details
typedef struct {
    double principal;
    double interest_rate;
    double term;
} MortgageDetails;

typedef struct {
    double monthly_payment;
    double total_interest_paid;
    double total_principal_paid;
} MortgageResult;

// Function to calculate monthly payment
double calculate_monthly_payment(MortgageDetails mortgage_details) {
    double interest_rate = mortgage_details.interest_rate / 100;
    double term = mortgage_details.term;
    double principal = mortgage_details.principal;

    double monthly_payment = (principal * interest_rate / (1 - pow(1 + interest_rate, -term))) / (1 - pow(1 + interest_rate, -1));

    return monthly_payment;
}

// Function to calculate total interest paid
double calculate_total_interest_paid(MortgageDetails mortgage_details, double monthly_payment) {
    double total_interest_paid = 0;
    double interest_rate = mortgage_details.interest_rate / 100;
    double term = mortgage_details.term;
    double principal = mortgage_details.principal;

    for (int i = 1; i <= term; i++) {
        total_interest_paid += (principal * interest_rate) / (1 - pow(1 + interest_rate, -i));
    }

    return total_interest_paid;
}

// Function to calculate total principal paid
double calculate_total_principal_paid(MortgageDetails mortgage_details, double monthly_payment) {
    double total_principal_paid = 0;
    double interest_rate = mortgage_details.interest_rate / 100;
    double term = mortgage_details.term;
    double principal = mortgage_details.principal;

    for (int i = 1; i <= term; i++) {
        total_principal_paid += monthly_payment / (1 - pow(1 + interest_rate, -i));
    }

    return total_principal_paid;
}

// Function to print results
void print_results(MortgageDetails mortgage_details, MortgageResult mortgage_result) {
    printf("Mortgage Details:\n");
    printf("Principal: $%.2f\n", mortgage_details.principal);
    printf("Interest Rate: %.2f%%\n", mortgage_details.interest_rate);
    printf("Term: %d months\n", mortgage_details.term);
    printf("\nMortgage Results:\n");
    printf("Monthly Payment: $%.2f\n", mortgage_result.monthly_payment);
    printf("Total Interest Paid: $%.2f\n", mortgage_result.total_interest_paid);
    printf("Total Principal Paid: $%.2f\n", mortgage_result.total_principal_paid);
}

// Main function
int main() {
    // Get mortgage details
    MortgageDetails mortgage_details;
    printf("Enter principal: ");
    scanf("%lf", &mortgage_details.principal);
    printf("Enter interest rate (as decimal): ");
    scanf("%lf", &mortgage_details.interest_rate);
    printf("Enter term (in months): ");
    scanf("%d", &mortgage_details.term);

    // Calculate monthly payment, total interest paid, and total principal paid
    double monthly_payment = calculate_monthly_payment(mortgage_details);
    double total_interest_paid = calculate_total_interest_paid(mortgage_details, monthly_payment);
    double total_principal_paid = calculate_total_principal_paid(mortgage_details, monthly_payment);

    // Create mortgage result structure
    MortgageResult mortgage_result;
    mortgage_result.monthly_payment = monthly_payment;
    mortgage_result.total_interest_paid = total_interest_paid;
    mortgage_result.total_principal_paid = total_principal_paid;

    // Print results
    print_results(mortgage_details, mortgage_result);

    return 0;
}