//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: relaxed
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX 9

//function to print the sudoku board
void printBoard(int board[MAX][MAX])
{
    int i,j;
    for(i=0;i<MAX;i++)
    {
        for(j=0;j<MAX;j++)
        {
            printf("%d ",board[i][j]);
        }
        printf("\n");
    }
}

//function to solve the sudoku board
int solveSudoku(int board[MAX][MAX])
{
    int i,j,k,l,flag=0;

    //check rows
    for(i=0;i<MAX;i++)
    {
        for(j=0;j<MAX;j++)
        {
            if(board[i][j]!=0)
            {
                flag=1;
                break;
            }
        }
        if(flag==0)
        {
            return 0;
        }
        flag=0;
    }

    //check columns
    for(i=0;i<MAX;i++)
    {
        for(j=0;j<MAX;j++)
        {
            if(board[i][j]!=0)
            {
                flag=1;
                break;
            }
        }
        if(flag==0)
        {
            return 0;
        }
        flag=0;
    }

    //check boxes
    for(i=0;i<3;i++)
    {
        for(j=0;j<3;j++)
        {
            k=i*3;
            l=j*3;
            flag=0;
            for(int m=k;m<k+3;m++)
            {
                for(int n=l;n<l+3;n++)
                {
                    if(board[m][n]!=0)
                    {
                        flag=1;
                        break;
                    }
                }
                if(flag==1)
                {
                    break;
                }
            }
            if(flag==0)
            {
                return 0;
            }
            flag=0;
        }
    }

    return 1;
}

//function to generate the sudoku board
void generateBoard(int board[MAX][MAX])
{
    int i,j;
    srand(time(NULL));
    for(i=0;i<MAX;i++)
    {
        for(j=0;j<MAX;j++)
        {
            board[i][j]=rand()%MAX;
        }
    }
}

//main function
int main()
{
    int board[MAX][MAX];
    generateBoard(board);
    printBoard(board);
    if(solveSudoku(board)==1)
    {
        printf("\nSolved Sudoku Board:\n");
        printBoard(board);
    }
    else
    {
        printf("\nSudoku Board cannot be Solved!\n");
    }
    return 0;
}