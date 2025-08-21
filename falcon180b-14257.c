//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define PI 3.14159265359

// Function to validate user input as a double
int validate_double(double *value, char *name) {
    char buffer[256];
    printf("Enter %s: ", name);
    if (fgets(buffer, 256, stdin) == NULL) {
        printf("Error reading input.\n");
        exit(1);
    }
    *value = atof(buffer);
    if (isnan(*value)) {
        printf("Invalid input. Please enter a valid number.\n");
        exit(1);
    }
    return 0;
}

// Function to calculate monthly mortgage payment
double calculate_mortgage_payment(double principal, double interest_rate, double term) {
    double payment = principal * interest_rate / (1 - pow(1 + interest_rate, -term));
    return payment;
}

// Function to calculate total interest paid over the life of the mortgage
double calculate_total_interest(double principal, double interest_rate, double term) {
    double payment = principal * interest_rate / (1 - pow(1 + interest_rate, -term));
    double interest_paid = payment * term - principal;
    return interest_paid;
}

int main() {
    double principal, interest_rate, term, payment, total_interest;

    // Get user input for mortgage parameters
    validate_double(&principal, "principal");
    validate_double(&interest_rate, "interest rate");
    validate_double(&term, "term");

    // Calculate mortgage payment
    payment = calculate_mortgage_payment(principal, interest_rate, term);

    // Calculate total interest paid over the life of the mortgage
    total_interest = calculate_total_interest(principal, interest_rate, term);

    // Print mortgage payment and total interest paid
    printf("Monthly mortgage payment: $%.2f\n", payment);
    printf("Total interest paid over the life of the mortgage: $%.2f\n", total_interest);

    return 0;
}