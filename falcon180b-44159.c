//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    double principal, rate, term, payment;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please enter the principal amount: ");
    scanf("%lf", &principal);

    printf("Please enter the interest rate: ");
    scanf("%lf", &rate);

    printf("Please enter the term of the mortgage in years: ");
    scanf("%d", &term);

    printf("Please choose a payment frequency:\n");
    printf("1. Monthly\n");
    printf("2. Bi-weekly\n");
    printf("3. Weekly\n");
    scanf("%d", &choice);

    double interest = rate / 1200;
    double monthly_rate = rate / 12;
    double monthly_payment;

    switch (choice) {
        case 1:
            monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -term * 12));
            printf("Your monthly payment is: $%.2lf\n", monthly_payment);
            break;
        case 2:
            monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -term * 6));
            printf("Your bi-weekly payment is: $%.2lf\n", monthly_payment / 2);
            break;
        case 3:
            monthly_payment = (principal * monthly_rate) / (1 - pow(1 + monthly_rate, -term * 4));
            printf("Your weekly payment is: $%.2lf\n", monthly_payment / 4);
            break;
        default:
            printf("Invalid choice. Please choose 1, 2 or 3.\n");
            break;
    }

    printf("Total interest paid: $%.2lf\n", principal * term * interest);

    return 0;
}