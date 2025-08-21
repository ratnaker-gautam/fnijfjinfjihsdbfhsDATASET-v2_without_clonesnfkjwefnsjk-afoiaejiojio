//Falcon-180B DATASET v1.0 Category: Educational ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

/* global variables */
int board[10][10];
int moves = 0;
int player = 1;
int game_over = 0;
int flag = 0;
int row, col;
int i, j;
int score = 0;

/* functions */
void init_board()
{
    int i, j;
    for(i = 0; i < 10; i++)
    {
        for(j = 0; j < 10; j++)
        {
            board[i][j] = 0;
        }
    }
}

void draw_board()
{
    int i, j;
    for(i = 0; i < 10; i++)
    {
        for(j = 0; j < 10; j++)
        {
            if(board[i][j] == 1)
            {
                printf("X ");
            }
            else if(board[i][j] == 2)
            {
                printf("O ");
            }
            else
            {
                printf("%d ", board[i][j]);
            }
        }
        printf("\n");
    }
}

int check_win()
{
    int i;
    for(i = 0; i < 10; i++)
    {
        if(board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][2]!= 0)
        {
            return 1;
        }
        else if(board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[2][i]!= 0)
        {
            return 1;
        }
    }

    if(board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[2][2]!= 0)
    {
        return 1;
    }
    else if(board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[2][0]!= 0)
    {
        return 1;
    }

    return 0;
}

int check_draw()
{
    int i, j;
    for(i = 0; i < 10; i++)
    {
        for(j = 0; j < 10; j++)
        {
            if(board[i][j] == 0)
            {
                return 0;
            }
        }
    }
    return 1;
}

int main()
{
    srand(time(NULL));
    init_board();
    draw_board();
    while(game_over == 0)
    {
        int choice;
        printf("\nPlayer %d's turn\n", player);
        printf("Enter your move: ");
        scanf("%d", &choice);
        row = choice / 3;
        col = choice % 3;

        if(board[row][col] == 0)
        {
            board[row][col] = player;
            moves++;
            player = (player % 2)? 1 : 2;

            if(check_win() == 1)
            {
                printf("\nPlayer %d wins!\n", player);
                game_over = 1;
            }
            else if(check_draw() == 1)
            {
                printf("\nIt's a draw.\n");
                game_over = 1;
            }
        }
        else
        {
            printf("Invalid move. Try again.\n");
        }
        draw_board();
    }
    return 0;
}

/* end of program */