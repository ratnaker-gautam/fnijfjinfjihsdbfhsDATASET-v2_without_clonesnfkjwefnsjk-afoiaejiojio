//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double principal, rate, time, payment, total_payment, total_interest;
    int choice;

    // Initialize variables
    principal = 0;
    rate = 0;
    time = 0;
    payment = 0;
    total_payment = 0;
    total_interest = 0;

    // Get user input for principal, rate, and time
    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate (%): ");
    scanf("%lf", &rate);

    printf("Enter time in years: ");
    scanf("%d", &time);

    // Calculate monthly rate and number of payments
    double monthly_rate = rate / (12 * 100);
    int num_payments = time * 12;

    // Calculate monthly payment
    payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -num_payments));

    // Calculate total payment and total interest
    total_payment = payment * num_payments;
    total_interest = total_payment - principal;

    // Display results
    printf("Monthly payment: $%.2f\n", payment);
    printf("Total payment: $%.2f\n", total_payment);
    printf("Total interest: $%.2f\n", total_interest);

    // Ask user if they want to calculate again
    printf("Do you want to calculate again? (y/n): ");
    scanf(" %c", &choice);

    if (choice == 'y' || choice == 'Y') {
        main();
    } else {
        return 0;
    }
}