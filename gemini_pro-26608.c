//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: happy
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    double rate;
    unsigned int term;
} Bank;

// Function to calculate the principal amount
double calculate_principal(double loan_amount, double interest_rate, unsigned int term) {
    // Convert the interest rate to a monthly rate
    double monthly_interest_rate = interest_rate / 1200;
    // Calculate the number of months in the term
    unsigned int months = term * 12;
    // Calculate the monthly payment
    double monthly_payment = (loan_amount * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -months));
    // Return the principal amount
    return monthly_payment * months;
}

// Function to calculate the total interest paid over the life of the loan
double calculate_total_interest(double loan_amount, double rate, unsigned int term) {
    // Get the principal amount
    double principal = calculate_principal(loan_amount, rate, term);
    // Calculate the total interest paid over the life of the loan
    double total_interest = principal - loan_amount;
    // Return the total interest paid
    return total_interest;
}

// Function to print a happy message
void print_happy_message() {
    printf("Congratulations! You're on your way to becoming a homeowner.");
}

// Main function
int main() {
    // Get the loan amount
    double loan_amount;
    printf("How much do you want to borrow? ");
    scanf("%lf", &loan_amount);
    // Get the interest rate
    double interest_rate;
    printf("What is the interest rate? ");
    scanf("%lf", &interest_rate);
    // Get the loan term
    unsigned int loan_term;
    printf("How long do you want the loan for? ");
    scanf("%u", &loan_term);
    // Get the bank name
    char bank_name[100];
    printf("Which bank would you like to get the loan from? ");
    scanf("%s", bank_name);
    // Create a new bank
    Bank bank = { .name = bank_name, .rate = interest_rate, .term = loan_term };
    // Calculate the principal amount
    double principal = calculate_principal(loan_amount, interest_rate, loan_term);
    // Calculate the total interest paid over the life of the loan
    double total_interest = calculate_total_interest(loan_amount, interest_rate, loan_term);
    // Print the results
    printf("You're borrowing %lf from %s.\n", loan_amount, bank.name);
    printf("The interest rate is %.2f%%.\n", bank.rate * 100);
    printf("The loan term is %u years.\n", bank.term);
    printf("The principal amount is %lf.\n", principal);
    printf("The total interest paid over the life of the loan is %lf.\n", total_interest);
    // Print a happy message
    print_happy_message();
    return 0;
}