//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    double principal, rate, term, monthly_payment, total_interest, total_payment;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount (in dollars): ");
    scanf("%lf", &principal);

    printf("Please enter the interest rate (in percentage): ");
    scanf("%lf", &rate);

    printf("Please enter the term (in years): ");
    scanf("%d", &term);

    printf("Please choose a payment frequency:\n");
    printf("1. Monthly\n");
    printf("2. Bi-weekly\n");
    printf("3. Weekly\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            monthly_payment = (principal * rate / 1200) * pow(1 + rate / 1200, term * 1200);
            total_interest = (monthly_payment * term * 1200) - principal;
            total_payment = monthly_payment * term * 1200;
            break;
        case 2:
            monthly_payment = (principal * rate / 2600) * pow(1 + rate / 2600, term * 2600);
            total_interest = (monthly_payment * term * 2600) - principal;
            total_payment = monthly_payment * term * 2600;
            break;
        case 3:
            monthly_payment = (principal * rate / 5200) * pow(1 + rate / 5200, term * 5200);
            total_interest = (monthly_payment * term * 5200) - principal;
            total_payment = monthly_payment * term * 5200;
            break;
        default:
            printf("Invalid choice. Please try again.\n");
            return 0;
    }

    printf("Monthly payment: $%.2lf\n", monthly_payment);
    printf("Total interest: $%.2lf\n", total_interest);
    printf("Total payment: $%.2lf\n", total_payment);

    return 0;
}