//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: rigorous
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

int main()
{
    int board[9][9];
    int i,j,k,n,count=0,flag=0;
    srand(time(NULL));
    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            board[i][j]=rand()%9+1;
            if(board[i][j]==0)
            {
                board[i][j]=rand()%9+1;
                count++;
            }
        }
    }
    printf("\n\n\t\t\t\t\tSUDOKU\n\n");
    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            printf(" %d ",board[i][j]);
        }
        printf("\n");
    }
    printf("\n\n\t\t\t\t\t");
    for(k=0;k<9;k++)
    {
        for(n=0;n<9;n++)
        {
            if(k%3==0 && n%3==0)
            {
                printf("+----+----+");
            }
            else if(k%3==0)
            {
                printf("+----+");
            }
            else if(n%3==0)
            {
                printf("+----+");
            }
            else
            {
                printf("+");
            }
        }
        printf("\n");
    }
    for(i=0;i<9;i++)
    {
        for(j=0;j<9;j++)
        {
            if(board[i][j]==0)
            {
                printf("\n\n\t\t\t\t\tEnter the number 1 to 9 to fill the box\n\n");
                scanf("%d",&board[i][j]);
                if(board[i][j]<1 || board[i][j]>9)
                {
                    printf("\n\n\t\t\t\t\tInvalid input please enter again\n\n");
                    i--;
                }
                else
                {
                    count--;
                }
            }
        }
    }
    if(count==0)
    {
        printf("\n\n\t\t\t\t\t\t\tCongratulations you have solved the Sudoku\n\n");
    }
    else
    {
        printf("\n\n\t\t\t\t\t\t\tSorry you have not solved the Sudoku\n\n");
    }
    return 0;
}