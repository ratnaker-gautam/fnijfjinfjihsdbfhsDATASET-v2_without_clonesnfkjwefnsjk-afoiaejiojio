//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUMBER_LENGTH 20

// Function to validate if a string is a number
int is_number(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len; i++) {
        if (!isdigit(str[i])) {
            return 0;
        }
    }
    return 1;
}

// Function to calculate mortgage payment
double calculate_mortgage_payment(double loan_amount, double interest_rate, int loan_term) {
    // Formula: P = L[c(1 + c)^n]/[(1 + c)^n - 1]
    // where P is the monthly payment, L is the loan amount, c is the monthly interest rate,
    // and n is the number of payments (loan term * 12)
    double monthly_interest_rate = interest_rate / 1200; // Convert annual interest rate to monthly
    int num_payments = loan_term * 12;
    double payment = loan_amount * monthly_interest_rate * pow(1 + monthly_interest_rate, num_payments) / (pow(1 + monthly_interest_rate, num_payments) - 1);
    return payment;
}

// Function to print mortgage payment details
void print_mortgage_details(double loan_amount, double interest_rate, int loan_term, double payment) {
    printf("Loan Amount: $%.2f\n", loan_amount);
    printf("Interest Rate: %.2f%%\n", interest_rate);
    printf("Loan Term: %d years\n", loan_term);
    printf("Monthly Payment: $%.2f\n", payment);
}

// Function to read input from user
void read_input(char *input, int max_length) {
    printf("Enter %s: ", input);
    fgets(input, max_length, stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character from input
}

// Main function
int main() {
    char loan_amount_str[MAX_NUMBER_LENGTH];
    char interest_rate_str[MAX_NUMBER_LENGTH];
    char loan_term_str[MAX_NUMBER_LENGTH];

    // Read input from user
    read_input(loan_amount_str, MAX_NUMBER_LENGTH);
    read_input(interest_rate_str, MAX_NUMBER_LENGTH);
    read_input(loan_term_str, MAX_NUMBER_LENGTH);

    // Convert strings to numbers
    double loan_amount = strtod(loan_amount_str, NULL);
    double interest_rate = strtod(interest_rate_str, NULL);
    int loan_term = strtol(loan_term_str, NULL, 10);

    // Validate input
    if (!is_number(loan_amount_str) ||!is_number(interest_rate_str) ||!is_number(loan_term_str)) {
        printf("Invalid input. Please enter numbers only.\n");
        return 1;
    }

    // Calculate mortgage payment
    double payment = calculate_mortgage_payment(loan_amount, interest_rate, loan_term);

    // Print mortgage payment details
    print_mortgage_details(loan_amount, interest_rate, loan_term, payment);

    return 0;
}