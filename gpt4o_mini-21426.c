//GPT-4o-mini DATASET v1.0 Category: Mortgage Calculator ; Style: Cryptic
#include <stdio.h>
#include <math.h>

#define TAX_RATE 0.01
#define INSURANCE_RATE 0.005

void print_intro() {
    printf("Welcome to the Mortgage Calculator!\n");
    printf("Let's calculate your monthly mortgage payments and more.\n\n");
}

double calculate_monthly_payment(double principal, double annual_interest_rate, int years) {
    double monthly_interest_rate = annual_interest_rate / 12 / 100;
    int total_payments = years * 12;
    double denominator = pow(1 + monthly_interest_rate, total_payments) - 1;

    if (denominator == 0) {
        return 0;
    }

    return (principal * monthly_interest_rate * pow(1 + monthly_interest_rate, total_payments)) / denominator;
}

double calculate_property_tax(double principal) {
    return principal * TAX_RATE / 12; // Monthly property tax
}

double calculate_insurance(double principal) {
    return principal * INSURANCE_RATE / 12; // Monthly insurance cost
}

void read_input(double *principal, double *annual_interest_rate, int *years) {
    printf("Enter the mortgage principal: $");
    scanf("%lf", principal);
    printf("Enter the annual interest rate (in percentage): ");
    scanf("%lf", annual_interest_rate);
    printf("Enter the term in years: ");
    scanf("%d", years);
}

void display_results(double principal, double monthly_payment, double property_tax, double insurance) {
    printf("\n--- Mortgage Payment Summary ---\n");
    printf("Principal Amount: $%.2f\n", principal);
    printf("Monthly Mortgage Payment: $%.2f\n", monthly_payment);
    printf("Monthly Property Tax: $%.2f\n", property_tax);
    printf("Monthly Insurance: $%.2f\n", insurance);
    printf("----------------------------------\n");
    printf("Total Monthly Payment: $%.2f\n", monthly_payment + property_tax + insurance);
    printf("----------------------------------\n");
}

int main() {
    double principal, annual_interest_rate;
    int years;

    print_intro();
    
    read_input(&principal, &annual_interest_rate, &years);

    double monthly_payment = calculate_monthly_payment(principal, annual_interest_rate, years);
    double property_tax = calculate_property_tax(principal);
    double insurance = calculate_insurance(principal);

    display_results(principal, monthly_payment, property_tax, insurance);

    return 0;
}