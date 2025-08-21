//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <ctype.h>

int main() {
    char input[100];
    double principal, rate, time;
    int period;
    double payment, total_payment, total_interest;

    // Initialize variables
    principal = 0.0;
    rate = 0.0;
    time = 0.0;
    period = 0;
    payment = 0.0;
    total_payment = 0.0;
    total_interest = 0.0;

    // Prompt user for input
    printf("Enter the principal amount (in dollars): ");
    fgets(input, 100, stdin);
    sscanf(input, "%lf", &principal);

    printf("Enter the annual interest rate (as a percentage): ");
    fgets(input, 100, stdin);
    sscanf(input, "%lf", &rate);

    printf("Enter the loan term (in years): ");
    fgets(input, 100, stdin);
    sscanf(input, "%lf", &time);

    printf("Enter the payment frequency (monthly, bi-weekly, weekly): ");
    fgets(input, 100, stdin);
    if (strcmp(input, "monthly") == 0) {
        period = 12;
    } else if (strcmp(input, "bi-weekly") == 0) {
        period = 26;
    } else if (strcmp(input, "weekly") == 0) {
        period = 52;
    } else {
        printf("Invalid payment frequency.\n");
        return 1;
    }

    // Calculate payment
    payment = (principal * rate * pow(1 + rate, time)) / (rate * (1 - pow(1 + rate, -period)));

    // Calculate total payment
    total_payment = payment * period;

    // Calculate total interest
    total_interest = total_payment - principal;

    // Print results
    printf("Monthly payment: $%.2f\n", payment);
    printf("Total payment: $%.2f\n", total_payment);
    printf("Total interest: $%.2f\n", total_interest);

    return 0;
}