//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

int main() {
    double principal, rate, term, payment;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Enter 1 to calculate monthly payment.\n");
    printf("Enter 2 to calculate total interest.\n");
    printf("Enter 3 to calculate total cost.\n");
    printf("Enter 4 to exit.\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter term in years: ");
            scanf("%d", &term);

            payment = principal * rate * pow(1 + rate, term) / (1 - pow(1 + rate, -term));

            printf("Monthly payment: $%.2lf\n", payment);
            break;

        case 2:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter term in years: ");
            scanf("%d", &term);

            payment = principal * rate * pow(1 + rate, term) / (1 - pow(1 + rate, -term));

            double interest = (payment * term * 12) - principal;

            printf("Total interest: $%.2lf\n", interest);
            break;

        case 3:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter term in years: ");
            scanf("%d", &term);

            payment = principal * rate * pow(1 + rate, term) / (1 - pow(1 + rate, -term));

            double cost = payment * term * 12;

            printf("Total cost: $%.2lf\n", cost);
            break;

        case 4:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
            break;
    }

    return 0;
}