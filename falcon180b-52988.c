//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double principal, rate, time, payment, total_interest, monthly_interest, balance;
    int num_payments, i;

    // Initialize variables
    principal = 0.0;
    rate = 0.0;
    time = 0.0;
    payment = 0.0;
    total_interest = 0.0;
    monthly_interest = 0.0;
    balance = 0.0;
    num_payments = 0;

    // Get user input for principal, rate, and time
    printf("Enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Enter the annual interest rate (%): ");
    scanf("%lf", &rate);

    printf("Enter the number of years: ");
    scanf("%d", &time);

    // Calculate monthly interest rate
    monthly_interest = rate / 1200.0;

    // Calculate number of payments
    num_payments = time * 12;

    // Calculate monthly payment
    payment = (principal * monthly_interest) / (1 - pow(1 + monthly_interest, -num_payments));

    // Calculate total interest paid
    total_interest = payment * num_payments - principal;

    // Calculate balance after each payment
    for (i = 0; i < num_payments; i++) {
        balance += payment;
        printf("Payment %d: $%.2f, Balance: $%.2f\n", i+1, payment, balance);
    }

    // Print summary
    printf("\nTotal Interest Paid: $%.2f\n", total_interest);

    return 0;
}