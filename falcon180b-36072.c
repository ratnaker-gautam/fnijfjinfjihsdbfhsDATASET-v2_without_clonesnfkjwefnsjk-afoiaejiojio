//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: calm
#include <stdio.h>
#include <math.h>

#define PI 3.14159265359

int main()
{
    int choice;
    double p, r, t, amount, emi;

    printf("Welcome to the Mortgage Calculator\n");
    printf("Please select an option:\n");
    printf("1. Calculate EMI\n");
    printf("2. Calculate loan amount\n");
    printf("3. Calculate interest rate\n");
    printf("4. Calculate tenure\n");
    printf("5. Exit\n");

    scanf("%d", &choice);

    switch(choice)
    {
        case 1:
            printf("Enter loan amount: ");
            scanf("%lf", &amount);
            printf("Enter interest rate: ");
            scanf("%lf", &r);
            printf("Enter tenure (in years): ");
            scanf("%lf", &t);
            emi = amount * r * pow((1 + r), t) / (t * (1 + r - pow(1 + r, -t)));
            printf("EMI: %.2lf\n", emi);
            break;

        case 2:
            printf("Enter EMI: ");
            scanf("%lf", &emi);
            printf("Enter interest rate: ");
            scanf("%lf", &r);
            printf("Enter tenure (in years): ");
            scanf("%lf", &t);
            amount = (emi * t) / (r * (1 - pow(1 + r, -t)));
            printf("Loan amount: %.2lf\n", amount);
            break;

        case 3:
            printf("Enter loan amount: ");
            scanf("%lf", &amount);
            printf("Enter tenure (in years): ");
            scanf("%lf", &t);
            r = (amount * t) / (amount - (amount * pow(1 + (r / 12), -t)));
            printf("Interest rate: %.2lf\n", r);
            break;

        case 4:
            printf("Enter loan amount: ");
            scanf("%lf", &amount);
            printf("Enter EMI: ");
            scanf("%lf", &emi);
            printf("Enter interest rate: ");
            scanf("%lf", &r);
            t = log((amount * (r * 12)) / (emi * (r * 12) - amount)) / log(1 + (r / 12));
            printf("Tenure: %.2lf years\n", t);
            break;

        case 5:
            printf("Exiting program...\n");
            break;

        default:
            printf("Invalid choice\n");
    }

    return 0;
}