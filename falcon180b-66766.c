//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: immersive
#include <stdio.h>
#include <math.h>

int main()
{
    double principal, rate, time, payment;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");
    printf("Please choose an option:\n");
    printf("1. Calculate Monthly Payment\n");
    printf("2. Calculate Total Interest\n");
    printf("3. Calculate Total Cost\n");
    printf("4. Exit\n");

    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            printf("Enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Enter the interest rate: ");
            scanf("%lf", &rate);
            printf("Enter the time period in years: ");
            scanf("%lf", &time);

            payment = principal * rate * pow((1 + rate), time) / (pow((1 + rate), time) - 1);

            printf("Monthly Payment: $%.2lf\n", payment);
            break;

        case 2:
            printf("Enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Enter the interest rate: ");
            scanf("%lf", &rate);
            printf("Enter the time period in years: ");
            scanf("%lf", &time);

            payment = principal * rate * pow((1 + rate), time) / (pow((1 + rate), time) - 1);

            printf("Total Interest: $%.2lf\n", principal * rate * time);
            break;

        case 3:
            printf("Enter the principal amount: ");
            scanf("%lf", &principal);
            printf("Enter the interest rate: ");
            scanf("%lf", &rate);
            printf("Enter the time period in years: ");
            scanf("%lf", &time);

            payment = principal * rate * pow((1 + rate), time) / (pow((1 + rate), time) - 1);

            printf("Total Cost: $%.2lf\n", principal + (principal * rate * time));
            break;

        case 4:
            printf("Thank you for using the Mortgage Calculator!\n");
            break;

        default:
            printf("Invalid choice. Please try again.\n");
            break;
    }

    return 0;
}