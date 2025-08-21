//Falcon-180B DATASET v1.0 Category: Sudoku solver ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define N 9
#define M 9

int board[N][M];
int checkRow[N],checkCol[M],checkBox[N/3][M/3];

void initBoard(int board[N][M])
{
    int i,j;
    for(i=0;i<N;i++)
        for(j=0;j<M;j++)
            board[i][j]=0;
}

void printBoard(int board[N][M])
{
    int i,j;
    for(i=0;i<N;i++)
    {
        for(j=0;j<M;j++)
        {
            if(board[i][j]==0)
                printf("_");
            else
                printf("%d",board[i][j]);
        }
        printf("\n");
    }
}

void generateBoard(int board[N][M])
{
    int i,j,k;
    int x,y;
    int count=0;

    srand(time(NULL));

    for(i=0;i<N;i++)
    {
        for(j=0;j<M;j++)
        {
            do
            {
                board[i][j]=rand()%9+1;
            }
            while(checkRow[board[i][j]] || checkCol[board[i][j]] || checkBox[i/3][j/3]);

            checkRow[board[i][j]]=1;
            checkCol[board[i][j]]=1;
            checkBox[i/3][j/3]=1;

            count++;
        }
    }
}

void solveBoard(int board[N][M])
{
    int i,j;
    int x,y;
    int num;

    for(i=0;i<N;i++)
    {
        for(j=0;j<M;j++)
        {
            if(board[i][j]==0)
            {
                for(num=1;num<=9;num++)
                {
                    if(checkRow[num] && checkCol[num] && checkBox[i/3][j/3])
                    {
                        board[i][j]=num;
                        checkRow[num]=0;
                        checkCol[num]=0;
                        checkBox[i/3][j/3]=0;
                        break;
                    }
                }
            }
        }
    }
}

int main()
{
    int board[N][M];
    int i,j;

    initBoard(board);
    generateBoard(board);
    printBoard(board);

    solveBoard(board);

    return 0;
}