//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: automated
#include<stdio.h>
#include<math.h>

int main()
{
    float principal, rate, time, emi;
    int choice;

    printf("Enter 1 to calculate EMI\n");
    printf("Enter 2 to calculate Principal\n");
    printf("Enter 3 to calculate Rate\n");
    printf("Enter 4 to calculate Time\n");

    scanf("%d",&choice);

    switch(choice)
    {
        case 1:
            printf("Enter Principal: ");
            scanf("%f",&principal);
            printf("Enter Rate: ");
            scanf("%f",&rate);
            printf("Enter Time: ");
            scanf("%f",&time);

            emi = principal*rate*pow(1+rate,time)/(1-pow(1+rate,time));

            printf("EMI: %.2f\n",emi);
            break;

        case 2:
            printf("Enter EMI: ");
            scanf("%f",&emi);
            printf("Enter Rate: ");
            scanf("%f",&rate);
            printf("Enter Time: ");
            scanf("%f",&time);

            principal = emi*rate*pow(1+rate,time)/(rate*(1-pow(1+rate,time)));

            printf("Principal: %.2f\n",principal);
            break;

        case 3:
            printf("Enter Principal: ");
            scanf("%f",&principal);
            printf("Enter EMI: ");
            scanf("%f",&emi);
            printf("Enter Time: ");
            scanf("%f",&time);

            rate = (emi*12-principal)*100/principal;

            printf("Rate: %.2f\n",rate);
            break;

        case 4:
            printf("Enter Principal: ");
            scanf("%f",&principal);
            printf("Enter EMI: ");
            scanf("%f",&emi);
            printf("Enter Rate: ");
            scanf("%f",&rate);

            time = log((principal*rate)/emi)/log(1+rate);

            printf("Time: %.2f\n",time);
            break;
    }

    return 0;
}