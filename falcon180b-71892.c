//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    double principal, rate, time, payment, interest, total_interest, total_payment;
    int payment_frequency;
    char payment_type;

    // Get input from user
    printf("Enter principal amount: ");
    scanf("%lf", &principal);

    printf("Enter interest rate: ");
    scanf("%lf", &rate);

    printf("Enter loan term in years: ");
    scanf("%d", &time);

    printf("Enter payment frequency (monthly, quarterly, semi-annual, annual): ");
    scanf(" %c", &payment_type);

    payment_frequency = 0;
    if (payment_type =='m' || payment_type == 'M') {
        payment_frequency = 12;
    } else if (payment_type == 'q' || payment_type == 'Q') {
        payment_frequency = 4;
    } else if (payment_type =='s' || payment_type == 'S') {
        payment_frequency = 2;
    } else if (payment_type == 'a' || payment_type == 'A') {
        payment_frequency = 1;
    } else {
        printf("Invalid payment frequency.\n");
        exit(1);
    }

    // Calculate monthly payment
    payment = principal * rate / (1 - pow(1 + rate, -time * payment_frequency));

    // Calculate total interest
    interest = payment * time * payment_frequency - principal;

    // Calculate total payment
    total_payment = payment * time * payment_frequency;

    // Print results
    printf("Monthly payment: $%.2f\n", payment);
    printf("Total interest: $%.2f\n", interest);
    printf("Total payment: $%.2f\n", total_payment);

    return 0;
}