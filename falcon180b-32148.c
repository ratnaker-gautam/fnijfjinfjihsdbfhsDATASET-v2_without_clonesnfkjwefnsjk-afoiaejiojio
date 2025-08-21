//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: dynamic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main()
{
    int n,i,j,k,sum=0,count=0;
    int a[10][10];

    srand(time(0));

    for(i=0;i<10;i++)
    {
        for(j=0;j<10;j++)
        {
            a[i][j]=rand()%100;
        }
    }

    printf("Before Sorting:\n");
    for(i=0;i<10;i++)
    {
        for(j=0;j<10;j++)
        {
            printf("%d ",a[i][j]);
        }
        printf("\n");
    }

    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            if(a[i][j]>a[i][j+1])
            {
                k=a[i][j];
                a[i][j]=a[i][j+1];
                a[i][j+1]=k;
            }
        }
    }

    printf("\nAfter Sorting:\n");
    for(i=0;i<10;i++)
    {
        for(j=0;j<10;j++)
        {
            printf("%d ",a[i][j]);
        }
        printf("\n");
    }

    return 0;
}