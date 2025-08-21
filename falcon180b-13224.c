//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    float principal, rate, time, payment, total_payment, total_interest;
    int choice;
    char ans;

    printf("Welcome to the Mortgage Calculator\n");
    printf("---------------------------------\n");

    do {
        printf("Enter 1 to calculate monthly payment\n");
        printf("Enter 2 to calculate total payment\n");
        printf("Enter 3 to calculate total interest\n");
        printf("Enter 4 to exit\n");
        printf("Your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter principal amount: ");
                scanf("%f", &principal);
                printf("Enter interest rate (in percentage): ");
                scanf("%f", &rate);
                printf("Enter time period (in years): ");
                scanf("%f", &time);

                payment = (principal * rate / 1200) * pow((1 + rate / 1200), time * 1200);
                total_payment = principal + (payment * time * 1200);
                total_interest = total_payment - principal;

                printf("Monthly payment: $%.2f\n", payment);
                printf("Total payment: $%.2f\n", total_payment);
                printf("Total interest: $%.2f\n", total_interest);
                break;

            case 2:
                printf("Enter principal amount: ");
                scanf("%f", &principal);
                printf("Enter interest rate (in percentage): ");
                scanf("%f", &rate);
                printf("Enter time period (in years): ");
                scanf("%f", &time);

                payment = (principal * rate / 1200) * pow((1 + rate / 1200), time * 1200);
                total_payment = principal + (payment * time * 1200);
                total_interest = total_payment - principal;

                printf("Total payment: $%.2f\n", total_payment);
                printf("Total interest: $%.2f\n", total_interest);
                break;

            case 3:
                printf("Enter principal amount: ");
                scanf("%f", &principal);
                printf("Enter interest rate (in percentage): ");
                scanf("%f", &rate);
                printf("Enter time period (in years): ");
                scanf("%f", &time);

                total_interest = principal * rate * time;

                printf("Total interest: $%.2f\n", total_interest);
                break;

            case 4:
                printf("Exiting...\n");
                break;

            default:
                printf("Invalid choice!\n");
        }

        printf("Do you want to continue? (y/n): ");
        scanf(" %c", &ans);

    } while (ans == 'y' || ans == 'Y');

    return 0;
}