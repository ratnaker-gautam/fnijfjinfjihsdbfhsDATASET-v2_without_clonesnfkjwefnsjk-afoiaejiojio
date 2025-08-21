//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: optimized
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>

int main()
{
    int n = 10;
    int i,j;
    double a[10][10],b[10][10],c[10][10];
    double sum;
    struct tm *t;
    time_t now;

    //initialize matrices
    for(i=0;i<n;i++)
    {
        for(j=0;j<n;j++)
        {
            a[i][j] = (double)rand()/RAND_MAX;
            b[i][j] = (double)rand()/RAND_MAX;
        }
    }

    //print matrices
    for(i=0;i<n;i++)
    {
        for(j=0;j<n;j++)
        {
            printf("%lf ",a[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    for(i=0;i<n;i++)
    {
        for(j=0;j<n;j++)
        {
            printf("%lf ",b[i][j]);
        }
        printf("\n");
    }

    //matrix multiplication
    for(i=0;i<n;i++)
    {
        for(j=0;j<n;j++)
        {
            for(int k=0;k<n;k++)
            {
                c[i][j] += a[i][k]*b[k][j];
            }
        }
    }

    //print result
    for(i=0;i<n;i++)
    {
        for(j=0;j<n;j++)
        {
            printf("%lf ",c[i][j]);
        }
        printf("\n");
    }

    //time taken
    time(&now);
    t = localtime(&now);
    printf("\nTime taken: %ld seconds\n",now-mktime(t));

    return 0;
}