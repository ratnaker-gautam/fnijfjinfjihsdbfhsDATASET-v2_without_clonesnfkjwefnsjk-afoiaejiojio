//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: systematic
#include <stdio.h>
#include <math.h>

#define PI 3.14159265358979323846

int main() {
    double principal, rate, time, payment, interest;
    int choice;

    printf("Welcome to Mortgage Calculator!\n");
    printf("Please choose an option:\n");
    printf("1. Calculate monthly payment\n");
    printf("2. Calculate total interest\n");
    printf("3. Calculate affordability\n");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter loan term in years: ");
            scanf("%lf", &time);

            payment = principal * rate * pow(1 + rate, time) / (1 - pow(1 + rate, -time));

            printf("Monthly payment: $%.2lf\n", payment);
            break;

        case 2:
            printf("Enter principal amount: ");
            scanf("%lf", &principal);
            printf("Enter interest rate: ");
            scanf("%lf", &rate);
            printf("Enter loan term in years: ");
            scanf("%lf", &time);

            interest = principal * rate * time;

            printf("Total interest: $%.2lf\n", interest);
            break;

        case 3:
            printf("Enter monthly income: ");
            scanf("%lf", &principal);
            printf("Enter monthly expenses: ");
            scanf("%lf", &rate);

            if (principal - rate >= 0) {
                printf("You can afford a mortgage.\n");
            } else {
                printf("You cannot afford a mortgage.\n");
            }
            break;

        default:
            printf("Invalid choice.\n");
            break;
    }

    return 0;
}