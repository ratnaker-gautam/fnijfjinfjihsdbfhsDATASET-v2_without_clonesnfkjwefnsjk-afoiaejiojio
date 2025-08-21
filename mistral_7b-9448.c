//MISTRAL-7B DATASET v1.0 Category: Mortgage Calculator ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

// Function to calculate mortgage payment
double mortgage_payment(double principal, double annual_rate, double years, double payment_frequency) {
    double monthly_rate = annual_rate / 12.0;
    double num_payments = years * 12;

    if (payment_frequency == 1) {
        return (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_payments));
    } else {
        return (principal * monthly_rate) * (1 + monthly_rate) / (1 - pow(1 + monthly_rate, -num_payments * payment_frequency));
    }
}

// Function to print mortgage information
void print_mortgage_info(double principal, double annual_rate, double years, double payment_frequency) {
    double monthly_payment = mortgage_payment(principal, annual_rate, years, payment_frequency);

    printf(" mortgage calculator\n");
    printf("---------------------\n");
    printf(" Principal: $%.2f\n", principal);
    printf(" Annual Interest Rate: %.2f%%\n", annual_rate);
    printf(" Number of Years: %d\n", (int)years);
    printf(" Payment Frequency: %s\n", payment_frequency == 1 ? "Monthly" : "Bi-weekly");
    printf("---------------------\n");
    printf(" Monthly Payment: $%.2f\n", monthly_payment);
    printf("---------------------\n");
}

int main() {
    char input[100];
    double principal, annual_rate, years, payment_frequency;

    printf(" cheerful mortgage calculator\n");
    printf("---------------------------\n");

    // Get user input for mortgage details
    printf("Enter principal amount: $");
    fgets(input, sizeof(input), stdin);
    sscanf(input, "%lf", &principal);

    printf("Enter annual interest rate (as percentage): ");
    fgets(input, sizeof(input), stdin);
    sscanf(input, "%lf%*c", &annual_rate);

    printf("Enter number of years: ");
    fgets(input, sizeof(input), stdin);
    sscanf(input, "%d", &years);

    printf("Enter payment frequency (1 for monthly, 2 for bi-weekly): ");
    fgets(input, sizeof(input), stdin);
    sscanf(input, "%d", &payment_frequency);

    // Print mortgage information
    print_mortgage_info(principal, annual_rate, years, payment_frequency);

    return 0;
}