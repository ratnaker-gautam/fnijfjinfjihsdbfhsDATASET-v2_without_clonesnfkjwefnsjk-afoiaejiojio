//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: genious
#include <stdio.h>
#include <math.h>
#define PI 3.14159265358979323846

int main()
{
    double principal, rate, term, payment, interest, total_interest, total_payment;
    int choice;

    printf("Welcome to the Mortgage Calculator!\n");

    while(1)
    {
        printf("\nPlease choose an option:\n");
        printf("1. Calculate Mortgage Payment\n");
        printf("2. Calculate Total Interest Paid\n");
        printf("3. Calculate Total Payment\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                printf("\nEnter the principal amount (in dollars): ");
                scanf("%lf", &principal);
                printf("Enter the annual interest rate (in percentage): ");
                scanf("%lf", &rate);
                printf("Enter the term of the mortgage (in years): ");
                scanf("%lf", &term);

                payment = principal * rate / (1 - pow(1 + rate, -term));

                printf("\nYour monthly mortgage payment is: $%.2lf\n", payment);
                break;

            case 2:
                printf("\nEnter the principal amount (in dollars): ");
                scanf("%lf", &principal);
                printf("Enter the annual interest rate (in percentage): ");
                scanf("%lf", &rate);
                printf("Enter the term of the mortgage (in years): ");
                scanf("%lf", &term);

                interest = principal * rate * term;

                printf("\nThe total interest paid over the life of the mortgage is: $%.2lf\n", interest);
                break;

            case 3:
                printf("\nEnter the principal amount (in dollars): ");
                scanf("%lf", &principal);
                printf("Enter the annual interest rate (in percentage): ");
                scanf("%lf", &rate);
                printf("Enter the term of the mortgage (in years): ");
                scanf("%lf", &term);

                payment = principal * rate / (1 - pow(1 + rate, -term));
                interest = principal * rate * term;
                total_payment = payment * term;
                total_interest = interest - principal;

                printf("\nThe total interest paid over the life of the mortgage is: $%.2lf\n", total_interest);
                printf("The total payment made over the life of the mortgage is: $%.2lf\n", total_payment);
                break;

            case 4:
                printf("\nExiting program...\n");
                break;

            default:
                printf("\nInvalid choice! Please try again.\n");
        }
    }

    return 0;
}