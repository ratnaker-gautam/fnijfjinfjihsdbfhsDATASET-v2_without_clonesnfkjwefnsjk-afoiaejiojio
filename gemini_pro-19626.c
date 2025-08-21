//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the two lovers
#define ROMEO "Romeo"
#define JULIET "Juliet"

// Define the mortgage terms
#define PRINCIPAL 100000.00
#define INTEREST_RATE 0.05
#define LOAN_TERM 30

// Declare the function to calculate the monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int loan_term);

// Declare the main function
int main() {
    // Print a welcome message
    printf("Welcome to the mortgage calculator, %s and %s!\n", ROMEO, JULIET);

    // Get the loan amount from the user
    double principal;
    printf("Enter the loan amount: ");
    scanf("%lf", &principal);

    // Get the interest rate from the user
    double interest_rate;
    printf("Enter the interest rate: ");
    scanf("%lf", &interest_rate);

    // Get the loan term from the user
    int loan_term;
    printf("Enter the loan term (in years): ");
    scanf("%d", &loan_term);

    // Calculate the monthly payment
    double monthly_payment = calculate_monthly_payment(principal, interest_rate, loan_term);

    // Print the monthly payment
    printf("Your monthly payment is: $%.2f\n", monthly_payment);

    // Print a goodbye message
    printf("Thank you for using the mortgage calculator, %s and %s!\n", ROMEO, JULIET);

    return 0;
}

// Define the function to calculate the monthly payment
double calculate_monthly_payment(double principal, double interest_rate, int loan_term) {
    // Calculate the monthly interest rate
    double monthly_interest_rate = interest_rate / 12;

    // Calculate the number of months in the loan term
    int num_months = loan_term * 12;

    // Calculate the monthly payment
    double monthly_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -num_months));

    return monthly_payment;
}