//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: Cryptic
#include<stdio.h>
#include<math.h>

int main()
{
    float p, r, t, i, n, m;
    int ch;

    printf("\nEnter loan amount: ");
    scanf("%f", &p);

    printf("\nEnter interest rate: ");
    scanf("%f", &r);

    printf("\nEnter time period in months: ");
    scanf("%f", &t);

    i = r / 1200;
    n = t * 12;
    m = p * i * (pow(1 + i, n) - 1) / (i * (1 + i) - 1);

    printf("\nMonthly payment: $%.2f", m);

    printf("\n\n1. Repayment Schedule");
    printf("\n2. Amortization Table");
    printf("\n3. Exit");

    printf("\nEnter your choice: ");
    scanf("%d", &ch);

    switch(ch)
    {
        case 1:
        {
            printf("\n\nRepayment Schedule\n");

            for(int i=1;i<=t;i++)
            {
                printf("\nMonth %d: $%.2f\n", i, m);
            }

            break;
        }

        case 2:
        {
            printf("\n\nAmortization Table\n");

            printf("\n\nMonth\tPayment\tPrincipal\tInterest\n");

            for(int i=1;i<=t;i++)
            {
                printf("\n%d\t\t$%.2f\t\t$%.2f\t\t$%.2f\n", i, m, p*i/n, m-p*i/n);
            }

            break;
        }

        case 3:
        {
            printf("\nExiting...");
            break;
        }

        default:
        {
            printf("\nInvalid choice!");
        }
    }

    return 0;
}