//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: calm
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>

int main()
{
    int i,j,n,m,k;
    float x,y,z,sum=0;
    char ch;
    printf("Enter the number of terms: ");
    scanf("%d",&n);

    //Generating random numbers
    srand(time(0));
    for(i=1;i<=n;i++)
    {
        x=rand()%100;
        sum+=x;
        printf("%d ",x);
    }
    printf("\n");

    //Calculating mean
    printf("Mean: %.2f\n",sum/n);

    //Entering a character
    printf("Enter a character: ");
    scanf(" %c",&ch);

    //Calculating ASCII value
    printf("ASCII value of %c is: %d\n",ch,ch);

    //Swapping variables
    printf("Enter two numbers: ");
    scanf("%d %d",&m,&k);
    x=m;
    y=k;
    m=x;
    k=y;
    printf("After swapping, m=%d and k=%d\n",m,k);

    //Calculating power
    printf("Enter a number and its power: ");
    scanf("%d %d",&x,&y);
    z=pow(x,y);
    printf("%.2f raised to the power %d is %.2f\n",x,y,z);

    return 0;
}