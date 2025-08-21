//GEMINI-pro DATASET v1.0 Category: Sudoku solver ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    int cells[9][9];
    int i,j,k,l,m,n,p,q,r,s,t,u,v,w,x,y,z;
    char str[81];
    gets(str);
    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            cells[i][j]=str[i*9+j]-'0';
        }
    }
    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            if(cells[i][j]==0)
            {
                for(k=1;k<=9;k++)
                {
                    z=0;
                    for(l=0;l<9;l++)
                    {
                        if(cells[l][j]==k||cells[i][l]==k)
                        {
                            z=1;
                        }
                    }
                    if(z==0)
                    {
                        for(l=0;l<3;l++)
                        {
                            for(m=0;m<3;m++)
                            {
                                if(cells[(i/3)*3+l][(j/3)*3+m]==k)
                                {
                                    z=1;
                                }
                            }
                        }
                    }
                    if(z==0)
                    {
                        cells[i][j]=k;
                        main();
                    }
                }
                cells[i][j]=0;
                return;
            }
        }
    }
    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            printf("%d",cells[i][j]);
        }
    }
    return 0;
}