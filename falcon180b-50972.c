//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define E 2.71828182845904523536

int main() {
    int choice;
    double loan, term, rate, monthly_payment, total_payment, total_interest;
    char input[10];

    printf("Welcome to the Mortgage Calculator!\n");

    do {
        printf("\nEnter your choice:\n");
        printf("1. Calculate monthly payment\n");
        printf("2. Calculate total payment\n");
        printf("3. Calculate total interest\n");
        printf("4. Exit\n");
        scanf("%s", input);

        switch (choice) {
        case 1:
            printf("\nEnter loan amount: ");
            scanf("%lf", &loan);
            printf("Enter term in years: ");
            scanf("%lf", &term);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);

            monthly_payment = loan * rate / (1 - pow(1 + rate, -term));

            printf("\nMonthly payment: $%.2f\n", monthly_payment);
            break;

        case 2:
            printf("\nEnter loan amount: ");
            scanf("%lf", &loan);
            printf("Enter term in years: ");
            scanf("%lf", &term);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);

            total_payment = loan * (rate * term / (1 - pow(1 + rate, -term)));

            printf("\nTotal payment: $%.2f\n", total_payment);
            break;

        case 3:
            printf("\nEnter loan amount: ");
            scanf("%lf", &loan);
            printf("Enter term in years: ");
            scanf("%lf", &term);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);

            total_interest = loan * rate * term;

            printf("\nTotal interest: $%.2f\n", total_interest);
            break;

        case 4:
            printf("\nExiting...\n");
            break;

        default:
            printf("\nInvalid choice! Please try again.\n");
        }

        printf("\nDo you want to continue? (y/n): ");
        scanf("%s", input);
    } while (input[0] == 'y' || input[0] == 'Y');

    return 0;
}