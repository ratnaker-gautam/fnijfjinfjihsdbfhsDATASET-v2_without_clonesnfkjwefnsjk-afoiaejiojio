//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>

// Function to calculate mortgage payment
// Principal loan amount, annual interest rate, loan term in years
double mortgage_payment(double principal, double annual_rate, int loan_term) {
    double rate = annual_rate / 12.0;
    int months = loan_term * 12;
    return round(principal * rate * pow(1 + rate, months) / (pow(1 + rate, months) - 1));
}

// Function to validate input
// String input, minimum and maximum values
bool is_valid_input(const char* input, double min, double max) {
    double value;
    if (sscanf(input, "%lf", &value) != 1) {
        return false;
    }
    if (value < min || value > max) {
        return false;
    }
    return true;
}

int main() {
    // Variables
    double principal, annual_rate, monthly_payment;
    int loan_term;
    char input[100];

    // Welcome message
    printf("Welcome to the Mortgage Calculator!\n");

    // Input validation and calculation
    do {
        printf("Enter loan principal: $");
        scanf("%s", input);
        if (!is_valid_input(input, 0.0, 1000000000.0)) {
            printf("Invalid input. Please enter a valid number.\n");
            continue;
        }
        principal = atof(input);

        printf("Enter annual interest rate: %\n");
        scanf("%s", input);
        if (!is_valid_input(input, 0.0, 100.0)) {
            printf("Invalid input. Please enter a valid percentage.\n");
            continue;
        }
        annual_rate = atof(input);

        printf("Enter loan term in years: ");
        scanf("%d", &loan_term);
        if (loan_term < 1 || loan_term > 50) {
            printf("Invalid input. Loan term must be between 1 and 50 years.\n");
            continue;
        }

        monthly_payment = mortgage_payment(principal, annual_rate, loan_term);
        printf("Monthly payment: $%.2f\n", monthly_payment);
        break;

    } while (true);

    return 0;
}