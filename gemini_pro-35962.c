//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

char grid[HEIGHT][WIDTH];
int dx[8]={-1,-1,-1,0,0,1,1,1}, dy[8]={-1,0,1,-1,1,-1,0,1};
int main()
{
    srand(time(NULL));
    int x,y,i,j,k,l,n,m,t,p,q,r,s;
    for(i=0;i<HEIGHT;i++)
        for(j=0;j<WIDTH;j++)
            grid[i][j]=' ';
    for(i=0;i<10000;i++)
    {
        x=rand()%WIDTH;
        y=rand()%HEIGHT;
        if(grid[y][x]==' ')
        {
            grid[y][x]='*';
            for(j=0;j<10000;j++)
            {
                k=rand()%8;
                l=rand()%8;
                m=x+dx[k];
                n=y+dy[l];
                if(m>=0 && m<WIDTH && n>=0 && n<HEIGHT && grid[n][m]==' ')
                {
                    grid[n][m]='*';
                    x=m;
                    y=n;
                    break;
                }
            }
        }
        for(p=0;p<HEIGHT;p++)
        {
            for(q=0;q<WIDTH;q++)
                printf("%c",grid[p][q]);
            printf("\n");
        }
        printf("\n");
        for(r=0;r<10000;r++)
        {
            s=rand()%100000;
            if(s==0)
                break;
        }
    }
    return 0;
}