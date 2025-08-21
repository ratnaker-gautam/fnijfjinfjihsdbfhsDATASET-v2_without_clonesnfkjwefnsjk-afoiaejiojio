//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: ephemeral
#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<string.h>

int main()
{
    int choice, max_iteration;
    double p, r, n, i, down_payment, max_loan, t, monthly_payment, total_payment;
    char name[20];

    printf("Enter your name: ");
    scanf("%s", name);

    printf("\nWelcome %s to the Mortgage Calculator\n", name);

    printf("\nEnter the principal amount: ");
    scanf("%lf", &p);

    printf("\nEnter the interest rate: ");
    scanf("%lf", &r);

    printf("\nEnter the number of years: ");
    scanf("%lf", &n);

    printf("\nEnter the down payment: ");
    scanf("%lf", &down_payment);

    max_iteration = 1000;

    for(i=0; i<max_iteration; i++)
    {
        t = (p*pow((1+r/12), 12*n))/(12*r*pow((1+r/12), 12*n-1)-p);

        if(t > 0 && t < 1)
        {
            break;
        }

        if(t == 0)
        {
            printf("\nError: Invalid Input\n");
            exit(0);
        }

        if(i == max_iteration-1)
        {
            printf("\nError: Maximum Iteration Limit Reached\n");
            exit(0);
        }
    }

    max_loan = p - down_payment;

    monthly_payment = (r*max_loan)/(1-pow((1+r/12), -12*n));

    total_payment = max_loan + (r*max_loan*pow((1+r/12), 12*n)-p);

    printf("\nMonthly Payment: $%.2lf\n", monthly_payment);

    printf("\nTotal Payment: $%.2lf\n", total_payment);

    return 0;
}