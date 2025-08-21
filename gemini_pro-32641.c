//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the input and output structures
typedef struct {
    double principal;
    double interest_rate;
    double loan_term;
} input_t;

typedef struct {
    double monthly_payment;
    double total_interest;
    double total_repayment;
} output_t;

// Function to calculate the monthly payment
double calculate_monthly_payment(input_t input) {
    double monthly_rate = (input.interest_rate / 100) / 12;
    double exponent = input.loan_term * 12;
    return input.principal * monthly_rate * pow((1 + monthly_rate), exponent) / (pow((1 + monthly_rate), exponent) - 1);
}

// Function to calculate the total interest paid
double calculate_total_interest(input_t input, double monthly_payment) {
    double total_interest = (monthly_payment * input.loan_term * 12) - input.principal;
    return total_interest;
}

// Function to calculate the total repayment amount
double calculate_total_repayment(input_t input, double monthly_payment) {
    double total_repayment = monthly_payment * input.loan_term * 12;
    return total_repayment;
}

// Function to print the output
void print_output(output_t output) {
    printf("Monthly payment: $%.2f\n", output.monthly_payment);
    printf("Total interest paid: $%.2f\n", output.total_interest);
    printf("Total repayment amount: $%.2f\n", output.total_repayment);
}

// Main function
int main() {
    // Get the input from the user
    input_t input;
    printf("Enter the principal amount: ");
    scanf("%lf", &input.principal);
    printf("Enter the interest rate (%%): ");
    scanf("%lf", &input.interest_rate);
    printf("Enter the loan term (years): ");
    scanf("%lf", &input.loan_term);

    // Calculate the monthly payment, total interest, and total repayment amount
    double monthly_payment = calculate_monthly_payment(input);
    double total_interest = calculate_total_interest(input, monthly_payment);
    double total_repayment = calculate_total_repayment(input, monthly_payment);

    // Create the output structure
    output_t output;
    output.monthly_payment = monthly_payment;
    output.total_interest = total_interest;
    output.total_repayment = total_repayment;

    // Print the output
    print_output(output);

    return 0;
}