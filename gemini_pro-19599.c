//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the structure to store the loan details
typedef struct loan {
    double principal;  // The principal amount of the loan
    double interest_rate;  // The annual interest rate on the loan
    int term;  // The term of the loan in years
    double monthly_payment;  // The monthly payment amount
    double total_interest;  // The total interest paid over the life of the loan
    double total_repayment;  // The total amount repaid over the life of the loan
} loan;

// Function to calculate the monthly payment amount
double calculate_monthly_payment(loan *l) {
    double r = l->interest_rate / 1200;  // Convert the annual interest rate to a monthly rate
    double n = l->term * 12;  // Convert the term to months
    double monthly_payment = (l->principal * r) / (1 - pow(1 + r, -n));
    return monthly_payment;
}

// Function to calculate the total interest paid over the life of the loan
double calculate_total_interest(loan *l) {
    double total_interest = (l->monthly_payment * l->term * 12) - l->principal;
    return total_interest;
}

// Function to calculate the total amount repaid over the life of the loan
double calculate_total_repayment(loan *l) {
    double total_repayment = l->monthly_payment * l->term * 12;
    return total_repayment;
}

// Function to print the loan details
void print_loan_details(loan *l) {
    printf("Loan Details:\n");
    printf("Principal Amount: $%.2f\n", l->principal);
    printf("Annual Interest Rate: %.2f%%\n", l->interest_rate * 100);
    printf("Term: %d years\n", l->term);
    printf("Monthly Payment: $%.2f\n", l->monthly_payment);
    printf("Total Interest: $%.2f\n", l->total_interest);
    printf("Total Repayment: $%.2f\n", l->total_repayment);
}

// Main function
int main() {
    // Declare the loan variable
    loan l;

    // Get the loan details from the user
    printf("Enter the principal amount: ");
    scanf("%lf", &l.principal);
    printf("Enter the annual interest rate: ");
    scanf("%lf", &l.interest_rate);
    printf("Enter the term in years: ");
    scanf("%d", &l.term);

    // Calculate the monthly payment amount
    l.monthly_payment = calculate_monthly_payment(&l);

    // Calculate the total interest paid over the life of the loan
    l.total_interest = calculate_total_interest(&l);

    // Calculate the total amount repaid over the life of the loan
    l.total_repayment = calculate_total_repayment(&l);

    // Print the loan details
    print_loan_details(&l);

    return 0;
}