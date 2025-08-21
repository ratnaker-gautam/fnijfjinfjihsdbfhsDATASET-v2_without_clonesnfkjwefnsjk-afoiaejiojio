//GEMINI-pro DATASET v1.0 Category: Checkers Game ; Style: irregular
#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<stdbool.h>
typedef struct _POS{int x,y;}POS;
typedef struct _BOARD{int board[8][8];}BOARD;
int board[8][8]={0,};

int isLegalMove(POS pos, int turn)
{
    int tx = pos.x;
    int ty = pos.y;
    if(board[tx][ty]!=0)return 0;
    
    if(board[tx-1][ty+1]==-turn&&board[tx-2][ty+2]==0)return 1;
    if(board[tx-1][ty-1]==-turn&&board[tx-2][ty-2]==0)return 1;
    
    if(turn==1)
    {
        if(board[tx+1][ty-1]==-turn&&board[tx+2][ty-2]==0)return 1;
        if(board[tx+1][ty+1]==-turn&&board[tx+2][ty+2]==0)return 1;
    }
    return 0;
}

int isGameOver()
{
    int i,j,cnt=0;
    for(i=0;i<8;++i)
    {
        for(j=0;j<8;++j)
        {
            if(board[i][j]==0)cnt++;
        }
    }

    if(cnt==0)return 1;
    cnt=0;
    for(i=0;i<8;++i)
    {
        for(j=0;j<8;++j)
        {
            if(board[i][j]==1)cnt++;
        }
    }
    if(cnt==0)return 1;

    cnt=0;
    for(i=0;i<8;++i)
    {
        for(j=0;j<8;++j)
        {
            if(board[i][j]==-1)cnt++;
        }
    }
    if(cnt==0)return 1;
    return 0;
}

void printBoard()
{
    int i,j;
    printf("  A B C D E F G H\n");
    printf("+-----------------+\n");
    for(i=7;i>=0;--i)
    {
        printf("%d|",i+1);
        for(j=0;j<8;++j)
        {
            if(board[i][j]==0)printf(". ");
            else if(board[i][j]==1)printf("O ");
            else printf("X ");
        }
        printf("|\n");
    }
    printf("+-----------------+\n");
}

int main()
{
    int i,j,x,y,turn=1;
    for(i=0;i<8;++i)
    {
        for(j=0;j<8;++j)
        {
            if((i+j)%2==1)
            {
                if(i<3)board[i][j]=-1;
                else if(i>4)board[i][j]=1;
            }
        }
    }
    while(1)
    {
        printBoard();
        if(isGameOver())break;
        while(1)
        {
            printf("Player %d's Turn(ex>E3): ",turn);
            char str[5];
            scanf("%s",str);
            x=str[0]-'A';
            y=str[1]-'1';
            
            if(x<0||x>7||y<0||y>7)
            {
                printf("Out of range!\n");
                continue;
            }
            if(isLegalMove((POS){x,y},turn)==0)
            {
                printf("Illegal Move!\n");
                continue;
            }
            break;
        }
        board[x][y]=turn;
        
        if(board[x-1][y+1]==-turn&&board[x-2][y+2]==0)
        {
            board[x-1][y+1]=0;
            board[x-2][y+2]=turn;
        }
        if(board[x-1][y-1]==-turn&&board[x-2][y-2]==0)
        {
            board[x-1][y-1]=0;
            board[x-2][y-2]=turn;
        }
        
        if(turn==1)
        {
            if(board[x+1][y-1]==-turn&&board[x+2][y-2]==0)
            {
                board[x+1][y-1]=0;
                board[x+2][y-2]=turn;
            }
            if(board[x+1][y+1]==-turn&&board[x+2][y+2]==0)
            {
                board[x+1][y+1]=0;
                board[x+2][y+2]=turn;
            }
        }
        
        turn*=-1;
    }
    printBoard();
    if(turn==1)printf("Player 2 Wins!\n");
    else printf("Player 1 Wins!\n");

    return 0;
}