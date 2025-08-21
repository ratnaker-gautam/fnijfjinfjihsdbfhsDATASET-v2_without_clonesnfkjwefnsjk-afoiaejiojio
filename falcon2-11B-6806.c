//Falcon2-11B DATASET v1.0 Category: Chess AI ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_BOARD_SIZE 8
#define MAX_PLAYER_MOVE_NUM 100

int isWinner(int board[][MAX_BOARD_SIZE]);
int getPlayerMove(int board[][MAX_BOARD_SIZE]);
void playMove(int board[][MAX_BOARD_SIZE], int playerMove);

int main()
{
    int board[MAX_BOARD_SIZE][MAX_BOARD_SIZE];
    int playerMove;

    for (int i = 0; i < MAX_BOARD_SIZE; i++)
    {
        for (int j = 0; j < MAX_BOARD_SIZE; j++)
        {
            board[i][j] = 0;
        }
    }

    do
    {
        playerMove = getPlayerMove(board);
        playMove(board, playerMove);
    } while (!isWinner(board));

    printf("Game over.\n");
    return 0;
}

int isWinner(int board[][MAX_BOARD_SIZE])
{
    int i, j, k;

    for (i = 0; i < MAX_BOARD_SIZE; i++)
    {
        for (j = 0; j < MAX_BOARD_SIZE; j++)
        {
            if (board[i][j] == 1 && board[i][j + 1] == 1 && board[i][j + 2] == 1 &&
                board[i + 1][j] == 1 && board[i + 2][j] == 1 && board[i + 3][j] == 1)
            {
                return 1;
            }
        }
    }

    for (i = 0; i < MAX_BOARD_SIZE; i++)
    {
        for (j = 0; j < MAX_BOARD_SIZE; j++)
        {
            if (board[i][j] == 2 && board[i][j + 1] == 2 && board[i][j + 2] == 2 &&
                board[i + 1][j] == 2 && board[i + 2][j] == 2 && board[i + 3][j] == 2)
            {
                return 2;
            }
        }
    }

    for (i = 0; i < MAX_BOARD_SIZE; i++)
    {
        for (j = 0; j < MAX_BOARD_SIZE; j++)
        {
            if (board[i][j] == 1 && board[i][j + 1] == 1 && board[i][j + 2] == 1 &&
                board[i + 1][j] == 1 && board[i + 2][j] == 1 && board[i + 3][j] == 1)
            {
                return 1;
            }
        }
    }

    for (i = 0; i < MAX_BOARD_SIZE; i++)
    {
        for (j = 0; j < MAX_BOARD_SIZE; j++)
        {
            if (board[i][j] == 2 && board[i][j + 1] == 2 && board[i][j + 2] == 2 &&
                board[i + 1][j] == 2 && board[i + 2][j] == 2 && board[i + 3][j] == 2)
            {
                return 2;
            }
        }
    }

    return 0;
}

int getPlayerMove(int board[][MAX_BOARD_SIZE])
{
    int i, j, k;
    int move;

    printf("Enter your move (row, column): ");
    scanf("%d %d", &i, &j);
    move = board[i][j];

    printf("Enter your move (row, column): ");
    scanf("%d %d", &i, &j);
    move |= board[i][j];

    printf("Enter your move (row, column): ");
    scanf("%d %d", &i, &j);
    move |= board[i][j];

    return move;
}

void playMove(int board[][MAX_BOARD_SIZE], int playerMove)
{
    int i, j, k;
    int move;

    move = playerMove & 0x00000001;
    board[i][j] |= move;

    move = playerMove & 0x00000002;
    board[i][j + 1] |= move;

    move = playerMove & 0x00000004;
    board[i][j + 2] |= move;

    move = playerMove & 0x00000008;
    board[i + 1][j] |= move;

    move = playerMove & 0x00000010;
    board[i + 2][j] |= move;

    move = playerMove & 0x00000020;
    board[i + 3][j] |= move;
}