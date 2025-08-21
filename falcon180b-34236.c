//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main() {
    float principal, rate, time, amount, payment;
    char choice;

    printf("Welcome to the Happy Mortgage Calculator!\n");
    printf("Let's calculate your mortgage today!\n");

    do {
        printf("\nEnter '1' to calculate mortgage payment\n");
        printf("Enter '2' to calculate total amount payable\n");
        printf("Enter '3' to calculate total interest payable\n");
        printf("Enter '4' to exit\n");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                printf("\nEnter principal amount: ");
                scanf("%f", &principal);
                printf("Enter interest rate: ");
                scanf("%f", &rate);
                printf("Enter time in years: ");
                scanf("%f", &time);

                amount = principal * pow((1 + rate/12), 12*time);
                payment = amount / (12*time);

                printf("\nYour monthly mortgage payment is: $%.2f\n", payment);
                break;

            case '2':
                printf("\nEnter principal amount: ");
                scanf("%f", &principal);
                printf("Enter interest rate: ");
                scanf("%f", &rate);
                printf("Enter time in years: ");
                scanf("%f", &time);

                amount = principal * pow((1 + rate/12), 12*time);

                printf("\nThe total amount payable is: $%.2f\n", amount);
                break;

            case '3':
                printf("\nEnter principal amount: ");
                scanf("%f", &principal);
                printf("Enter interest rate: ");
                scanf("%f", &rate);
                printf("Enter time in years: ");
                scanf("%f", &time);

                amount = principal * pow((1 + rate/12), 12*time) - principal;

                printf("\nThe total interest payable is: $%.2f\n", amount);
                break;

            case '4':
                printf("\nThank you for using the Happy Mortgage Calculator!\n");
                break;

            default:
                printf("\nInvalid choice. Please try again.\n");
        }
    } while (choice!= '4');

    return 0;
}