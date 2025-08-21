//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MONTHS_PER_YEAR 12

// Function to calculate mortgage payment
double calculate_mortgage_payment(double principal, double interest_rate, double loan_term_years) {
    double monthly_interest_rate = interest_rate / MONTHS_PER_YEAR;
    double monthly_payment = (principal * monthly_interest_rate) / (1 - pow(1 + monthly_interest_rate, -loan_term_years * MONTHS_PER_YEAR));
    return monthly_payment;
}

int main() {
    double principal, interest_rate, loan_term_years, monthly_payment;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Enter the loan amount: $");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate: %%");
    scanf("%lf", &interest_rate);

    printf("Enter the loan term in years: ");
    scanf("%lf", &loan_term_years);

    monthly_payment = calculate_mortgage_payment(principal, interest_rate, loan_term_years);

    printf("Your monthly mortgage payment is: $%.2f\n", monthly_payment);

    return 0;
}

// Function to check if a number is an integer
int is_integer(double num) {
    return (floor(num) == num);
}

// Function to validate user input for a number
void get_valid_number(char *message, double *number) {
    double input;
    int is_valid = 0;

    printf("%s", message);
    scanf("%lf", &input);

    while (!is_valid) {
        if (is_integer(input)) {
            *number = input;
            is_valid = 1;
        } else {
            printf("Invalid input. Please enter an integer value.\n");
            printf("%s", message);
            scanf("%lf", &input);
        }
    }
}