//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the loan terms
#define INTEREST_RATE 0.05
#define LOAN_TERM 30

// Define the maximum number of characters in a string
#define MAX_CHAR 100

// Define the structure of a loan
typedef struct {
    double principal;
    double interest_rate;
    int term;
    double monthly_payment;
} loan_t;

// Declare the functions
loan_t* create_loan(double principal, double interest_rate, int term);
void print_loan(loan_t* loan);
double calculate_monthly_payment(loan_t* loan);

// Define the main function
int main() {
    // Declare the variables
    char input[MAX_CHAR];
    double principal;
    double interest_rate;
    int term;
    loan_t* loan;

    // Get the input from the user
    printf("Enter the loan principal: ");
    fgets(input, MAX_CHAR, stdin);
    principal = strtod(input, NULL);

    printf("Enter the loan interest rate: ");
    fgets(input, MAX_CHAR, stdin);
    interest_rate = strtod(input, NULL);

    printf("Enter the loan term: ");
    fgets(input, MAX_CHAR, stdin);
    term = strtol(input, NULL, 10);

    // Create the loan
    loan = create_loan(principal, interest_rate, term);

    // Print the loan
    print_loan(loan);

    // Calculate the monthly payment
    double monthly_payment = calculate_monthly_payment(loan);

    // Print the monthly payment
    printf("The monthly payment is: %.2f\n", monthly_payment);

    // Free the memory
    free(loan);

    return 0;
}

// Define the create_loan function
loan_t* create_loan(double principal, double interest_rate, int term) {
    // Allocate the memory for the loan
    loan_t* loan = malloc(sizeof(loan_t));

    // Set the loan terms
    loan->principal = principal;
    loan->interest_rate = interest_rate;
    loan->term = term;

    // Calculate the monthly payment
    loan->monthly_payment = calculate_monthly_payment(loan);

    // Return the loan
    return loan;
}

// Define the print_loan function
void print_loan(loan_t* loan) {
    // Print the loan terms
    printf("Loan principal: %.2f\n", loan->principal);
    printf("Loan interest rate: %.2f\n", loan->interest_rate);
    printf("Loan term: %d\n", loan->term);
}

// Define the calculate_monthly_payment function
double calculate_monthly_payment(loan_t* loan) {
    // Calculate the monthly payment
    double monthly_payment = (loan->principal * loan->interest_rate) / (1 - pow(1 + loan->interest_rate, -loan->term));

    // Return the monthly payment
    return monthly_payment;
}