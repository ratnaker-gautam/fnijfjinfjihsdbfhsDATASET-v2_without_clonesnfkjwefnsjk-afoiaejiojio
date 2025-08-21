//Falcon-180B DATASET v1.0 Category: Bingo Simulator ; Style: Claude Shannon
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main()
{
    int i,j,k,l,m,n,o,p,q,r,s,t,u,v,w,x,y,z;
    char a[5][5];
    srand(time(0));
    for(i=0;i<5;i++)
    {
        for(j=0;j<5;j++)
        {
            a[i][j]=' ';
        }
    }
    for(i=0;i<5;i++)
    {
        for(j=0;j<5;j++)
        {
            a[i][j]=(rand()%26)+'A';
        }
    }
    printf("Welcome to BINGO\n\n");
    printf("Your Bingo Card:\n\n");
    for(i=0;i<5;i++)
    {
        for(j=0;j<5;j++)
        {
            printf("%c ",a[i][j]);
        }
        printf("\n");
    }
    printf("\n");
    int flag=0;
    int num=0;
    while(1)
    {
        printf("Enter a number between 1 and 75:");
        scanf("%d",&num);
        if(num<1 || num>75)
        {
            printf("Invalid Input\n");
            continue;
        }
        flag=1;
        printf("\n");
        for(i=0;i<5;i++)
        {
            for(j=0;j<5;j++)
            {
                if(a[i][j]==(char)(num%26+'A'))
                {
                    a[i][j]='X';
                }
            }
        }
        for(i=0;i<5;i++)
        {
            for(j=0;j<5;j++)
            {
                if(a[i][j]!='X')
                {
                    flag=0;
                }
            }
        }
        if(flag==1)
        {
            printf("BINGO! You Win!\n");
            break;
        }
    }
    return 0;
}