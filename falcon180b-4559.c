//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: satisfied
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define HEIGHT 50
#define WIDTH 100
#define DROPS 500

int main()
{
    int i,j,k;
    char weather[HEIGHT][WIDTH];
    int count=0;
    int raindrops[DROPS];
    int temp;
    srand(time(0));

    for(i=0;i<HEIGHT;i++)
        for(j=0;j<WIDTH;j++)
            weather[i][j]='.';

    for(k=0;k<DROPS;k++)
        raindrops[k]=0;

    while(1)
    {
        system("clear");
        for(i=0;i<HEIGHT;i++)
        {
            for(j=0;j<WIDTH;j++)
            {
                if(weather[i][j]=='.')
                    printf("\033[1;32m%c\033[0m",weather[i][j]);
                else if(weather[i][j]=='*')
                    printf("\033[1;31m%c\033[0m",weather[i][j]);
            }
        }
        printf("\n");
        fflush(stdout);
        usleep(50000);

        for(i=0;i<HEIGHT;i++)
        {
            for(j=0;j<WIDTH;j++)
            {
                if(weather[i][j]=='*' && raindrops[count]==0)
                {
                    weather[i][j]='.';
                    raindrops[count]++;
                }
                else if(weather[i][j]=='.' && raindrops[count]==0)
                {
                    weather[i][j]='*';
                    raindrops[count]++;
                }
                else if(weather[i][j]=='*' && raindrops[count]!=0)
                {
                    weather[i][j]='.';
                    raindrops[count]++;
                }
                else if(weather[i][j]=='.' && raindrops[count]!=0)
                {
                    weather[i][j]='*';
                    raindrops[count]++;
                }
            }
        }
        count=(count+1)%DROPS;
    }

    return 0;
}