//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159

int main() {
    double principal, rate, term, payment, total_interest, monthly_interest;
    int choice;

    while (1) {
        printf("\nWelcome to the Mortgage Calculator!\n");
        printf("Please enter your choice:\n");
        printf("1. Calculate mortgage payment\n");
        printf("2. Calculate total interest paid\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("\nEnter mortgage principal: ");
            scanf("%lf", &principal);

            printf("Enter mortgage rate: ");
            scanf("%lf", &rate);

            printf("Enter mortgage term in years: ");
            scanf("%d", &term);

            payment = principal * rate / (1 - pow(1 + rate, -term * 12));

            printf("\nYour monthly mortgage payment is: $%.2lf\n", payment);
            break;

        case 2:
            printf("\nEnter mortgage principal: ");
            scanf("%lf", &principal);

            printf("Enter mortgage rate: ");
            scanf("%lf", &rate);

            printf("Enter mortgage term in years: ");
            scanf("%d", &term);

            total_interest = principal * rate * term;

            printf("\nTotal interest paid over the life of the mortgage: $%.2lf\n", total_interest);
            break;

        case 3:
            printf("\nThank you for using the Mortgage Calculator!\n");
            exit(0);

        default:
            printf("\nInvalid choice. Please try again.\n");
        }
    }

    return 0;
}