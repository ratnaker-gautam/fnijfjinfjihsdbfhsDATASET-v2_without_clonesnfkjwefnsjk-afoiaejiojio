//Code Llama-13B DATASET v1.0 Category: Mortgage Calculator ; Style: Ken Thompson
// A unique C Mortgage Calculator example program in a Ken Thompson style

#include <stdio.h>
#include <stdlib.h>

// Define the struct to store the mortgage details
struct mortgage {
    int principal;
    int interest;
    int repayment_period;
    int repayment_frequency;
};

// Define the struct to store the loan details
struct loan {
    int amount;
    int interest_rate;
    int repayment_period;
    int repayment_frequency;
};

// Function to calculate the mortgage amount
int calculate_mortgage_amount(struct mortgage mortgage) {
    return mortgage.principal * (1 + mortgage.interest / 100) * mortgage.repayment_period * mortgage.repayment_frequency;
}

// Function to calculate the monthly repayment amount
int calculate_monthly_repayment_amount(struct loan loan) {
    return loan.amount * (loan.interest_rate / 100) / (1 - pow(1 + loan.interest_rate / 100, -loan.repayment_period * loan.repayment_frequency));
}

// Main function
int main() {
    // Define the mortgage details
    struct mortgage mortgage = {
        .principal = 200000,
        .interest = 5,
        .repayment_period = 30,
        .repayment_frequency = 12
    };

    // Define the loan details
    struct loan loan = {
        .amount = 100000,
        .interest_rate = 6,
        .repayment_period = 30,
        .repayment_frequency = 12
    };

    // Calculate the mortgage amount
    int mortgage_amount = calculate_mortgage_amount(mortgage);

    // Calculate the monthly repayment amount
    int monthly_repayment_amount = calculate_monthly_repayment_amount(loan);

    // Print the results
    printf("Mortgage amount: %d\n", mortgage_amount);
    printf("Monthly repayment amount: %d\n", monthly_repayment_amount);

    return 0;
}