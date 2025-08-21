//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: genious
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

//Function to calculate the sum of series
double sum_series(double a, double r, int n)
{
    double sum=a;
    for(int i=1;i<=n;i++)
    {
        sum=sum+pow(r,i)*a;
    }
    return sum;
}

int main()
{
    int n,i,j;
    double r,a;

    //Taking input from user
    printf("Enter the value of n: ");
    scanf("%d",&n);

    //Taking input from user
    printf("Enter the value of r: ");
    scanf("%lf",&r);

    //Taking input from user
    printf("Enter the value of a: ");
    scanf("%lf",&a);

    //Calculating the sum of series
    double sum=sum_series(a,r,n);

    //Printing the pattern
    for(i=1;i<=n;i++)
    {
        for(j=1;j<=n-i;j++)
        {
            printf(" ");
        }
        for(j=1;j<=2*i-1;j++)
        {
            printf("* ");
        }
        printf("\n");
    }

    //Printing the sum of series
    printf("The sum of series is: %.2lf",sum);

    return 0;
}