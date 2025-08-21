//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: medieval
#include<stdio.h>
#include<stdlib.h>

int main()
{
    int i,j,k,l,m,n,o;

    printf("\n\n");

    for(i=0;i<=10;i++)
    {
        for(j=0;j<=10-i;j++)
        {
            printf(" ");
        }
        for(k=0;k<=2*i-1;k++)
        {
            printf("*");
        }
        printf("\n");
    }

    printf("\n");

    for(i=0;i<=10;i++)
    {
        for(j=0;j<=10-i;j++)
        {
            printf(" ");
        }
        for(l=0;l<=2*i-1;l++)
        {
            printf("*");
        }
        printf("\n");
    }

    printf("\n");

    for(i=0;i<=10;i++)
    {
        for(m=0;m<=10-i;m++)
        {
            printf(" ");
        }
        for(n=0;n<=2*i-1;n++)
        {
            printf("*");
        }
        printf("\n");
    }

    printf("\n");

    for(i=0;i<=10;i++)
    {
        for(o=0;o<=10-i;o++)
        {
            printf(" ");
        }
        for(n=0;n<=2*i-1;n++)
        {
            printf("*");
        }
        printf("\n");
    }

    return 0;
}