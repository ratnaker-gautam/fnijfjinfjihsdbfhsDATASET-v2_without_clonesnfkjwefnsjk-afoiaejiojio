//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    int choice;
    double principal, rate, term, monthly_payment, total_payment, balloon_payment;

    printf("Welcome to the Funny Mortgage Calculator!\n");
    printf("Please choose an option:\n");
    printf("1. Calculate monthly payment\n");
    printf("2. Calculate total payment\n");
    printf("3. Calculate balloon payment\n");
    scanf("%d", &choice);

    switch(choice) {
        case 1:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter term in years: ");
            scanf("%lf", &term);

            monthly_payment = principal * rate / (1 - pow(1 + rate, -term*12));

            printf("Your monthly payment is: $%.2lf\n", monthly_payment);
            break;

        case 2:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter term in years: ");
            scanf("%lf", &term);

            total_payment = principal * (rate * term);

            printf("Your total payment is: $%.2lf\n", total_payment);
            break;

        case 3:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter term in years: ");
            scanf("%lf", &term);

            balloon_payment = principal * pow(1 + rate, term*12);

            printf("Your balloon payment is: $%.2lf\n", balloon_payment);
            break;

        default:
            printf("Invalid option! Please try again.\n");
    }

    return 0;
}