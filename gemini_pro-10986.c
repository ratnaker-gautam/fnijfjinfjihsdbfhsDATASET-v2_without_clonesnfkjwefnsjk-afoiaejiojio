//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

// Define the loan structure
typedef struct loan {
    double principal;
    double interest_rate;
    int term;
} loan_t;

// Define the payment structure
typedef struct payment {
    double principal;
    double interest;
    double total;
} payment_t;

// Function to calculate the monthly payment
payment_t calculate_payment(loan_t loan) {
    // Calculate the monthly interest rate
    double monthly_interest_rate = loan.interest_rate / 12;

    // Calculate the number of months in the loan term
    int num_months = loan.term * 12;

    // Calculate the monthly payment
    double monthly_payment = loan.principal * (monthly_interest_rate * pow(1 + monthly_interest_rate, num_months)) / (pow(1 + monthly_interest_rate, num_months) - 1);

    // Return the payment
    return (payment_t) {
        .principal = monthly_payment - (monthly_interest_rate * loan.principal),
        .interest = monthly_interest_rate * loan.principal,
        .total = monthly_payment
    };
}

// Function to print the loan information
void print_loan_info(loan_t loan) {
    printf("Loan Amount: $%.2f\n", loan.principal);
    printf("Interest Rate: %.2f%%\n", loan.interest_rate * 100);
    printf("Loan Term: %d years\n", loan.term);
}

// Function to print the payment information
void print_payment_info(payment_t payment) {
    printf("Monthly Payment: $%.2f\n", payment.total);
    printf("Principal Paid: $%.2f\n", payment.principal);
    printf("Interest Paid: $%.2f\n", payment.interest);
}

// Function to get user input
void get_user_input(loan_t *loan) {
    // Get the loan amount
    printf("Enter the loan amount: ");
    scanf("%lf", &loan->principal);

    // Get the interest rate
    printf("Enter the interest rate (%%): ");
    scanf("%lf", &loan->interest_rate);

    // Get the loan term
    printf("Enter the loan term (years): ");
    scanf("%d", &loan->term);
}

// Main function
int main() {
    // Get user input
    loan_t loan;
    get_user_input(&loan);

    // Calculate the monthly payment
    payment_t payment = calculate_payment(loan);

    // Print the loan information
    print_loan_info(loan);

    // Print the payment information
    print_payment_info(payment);

    return 0;
}