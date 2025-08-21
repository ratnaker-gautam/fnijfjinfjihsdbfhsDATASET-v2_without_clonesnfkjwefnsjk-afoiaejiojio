//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    float principal, rate, time, payment;

    // Input validation loop
    while (1) {
        printf("Enter principal amount: ");
        if (scanf("%f", &principal)!= 1) {
            printf("Invalid input. Please enter a number.\n");
            fflush(stdin);
            continue;
        }
        if (principal <= 0) {
            printf("Principal amount must be greater than zero.\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Enter interest rate (%): ");
        if (scanf("%f", &rate)!= 1) {
            printf("Invalid input. Please enter a number.\n");
            fflush(stdin);
            continue;
        }
        if (rate < 0 || rate > 100) {
            printf("Interest rate must be between 0 and 100.\n");
            continue;
        }
        break;
    }

    while (1) {
        printf("Enter loan term (years): ");
        if (scanf("%f", &time)!= 1) {
            printf("Invalid input. Please enter a number.\n");
            fflush(stdin);
            continue;
        }
        if (time <= 0) {
            printf("Loan term must be greater than zero.\n");
            continue;
        }
        break;
    }

    // Calculate monthly payment
    payment = (principal * rate / 1200) / (1 - pow(1 + rate / 1200, -time * 12));

    // Display results
    printf("Monthly payment: $%.2f\n", payment);
    printf("Total interest paid: $%.2f\n", principal * rate * time - principal);

    return 0;
}