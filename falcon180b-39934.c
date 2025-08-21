//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define PI 3.14159

// Define the structure of a mortgage
typedef struct {
    char name[50];
    double principal;
    double interest_rate;
    int term_in_years;
} Mortgage;

// Function to calculate monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int term_in_years) {
    double monthly_interest_rate = interest_rate / 12;
    double term_in_months = term_in_years * 12;
    return (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -term_in_months));
}

// Function to calculate total interest paid
double calculate_total_interest(double principal, double interest_rate, int term_in_years) {
    double monthly_interest_rate = interest_rate / 12;
    double term_in_months = term_in_years * 12;
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, term_in_years);
    double total_interest = (monthly_payment * term_in_months) - principal;
    return total_interest;
}

// Function to display mortgage details
void display_mortgage_details(Mortgage mortgage) {
    printf("Name: %s\n", mortgage.name);
    printf("Principal: $%.2f\n", mortgage.principal);
    printf("Interest Rate: %.2f%%\n", mortgage.interest_rate * 100);
    printf("Term: %d years\n", mortgage.term_in_years);
    printf("Monthly Payment: $%.2f\n", calculate_monthly_payment(mortgage.principal, mortgage.interest_rate, mortgage.term_in_years));
    printf("Total Interest Paid: $%.2f\n", calculate_total_interest(mortgage.principal, mortgage.interest_rate, mortgage.term_in_years));
}

// Main function
int main() {
    Mortgage mortgage;
    printf("Enter your name: ");
    scanf("%s", mortgage.name);
    printf("Enter the principal amount: ");
    scanf("%lf", &mortgage.principal);
    printf("Enter the interest rate: ");
    scanf("%lf", &mortgage.interest_rate);
    printf("Enter the term in years: ");
    scanf("%d", &mortgage.term_in_years);
    printf("\n");
    display_mortgage_details(mortgage);
    return 0;
}