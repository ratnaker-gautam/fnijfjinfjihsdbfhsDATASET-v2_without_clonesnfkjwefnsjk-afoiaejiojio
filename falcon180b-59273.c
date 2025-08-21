//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    int n;
    double P, R, T, I, M;
    char choice;

    // Initialize variables
    P = 0;
    R = 0;
    T = 0;
    I = 0;
    M = 0;

    // Get user input for principal amount
    printf("Enter the principal amount: ");
    scanf("%lf", &P);

    // Get user input for interest rate
    printf("Enter the interest rate: ");
    scanf("%lf", &R);

    // Get user input for time period in years
    printf("Enter the time period in years: ");
    scanf("%d", &T);

    // Get user input for payment frequency
    printf("Enter the payment frequency (m for monthly, y for yearly): ");
    scanf(" %c", &choice);

    // Calculate interest rate per payment period
    if (choice =='m') {
        R = R / 12;
    }

    // Calculate number of payments
    if (choice =='m') {
        n = T * 12;
    } else {
        n = T;
    }

    // Calculate monthly payment
    if (choice =='m') {
        M = (P * R) / (1 - pow(1 + R, -n));
    } else {
        M = (P * R) / (n * (1 - pow(1 + R, -n)));
    }

    // Calculate total interest paid
    if (choice =='m') {
        I = (M * n) - P;
    } else {
        I = (M * T) - P;
    }

    // Print results
    printf("Monthly payment: $%.2lf\n", M);
    printf("Total interest paid: $%.2lf\n", I);

    return 0;
}