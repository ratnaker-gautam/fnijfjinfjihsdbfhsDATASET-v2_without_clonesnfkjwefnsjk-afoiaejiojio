//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: visionary
#include<stdio.h>
#include<stdlib.h>

#define BOARD_SIZE 8

struct Board
{
    int board[BOARD_SIZE][BOARD_SIZE];
    int player;
};

void printBoard(struct Board board);
void printMove(struct Board board, int row, int col, int direction);
int getMove(struct Board board, int row, int col, int direction);

int main()
{
    struct Board board;
    board.player = 0;
    int row, col, direction;

    // Initialization of board
    for (row = 0; row < BOARD_SIZE; row++)
    {
        for (col = 0; col < BOARD_SIZE; col++)
        {
            board.board[row][col] = 0;
        }
    }

    while (1)
    {
        printBoard(board);
        printf("Enter row, column and direction (r,c,d): ");
        scanf("%d%d%d", &row, &col, &direction);

        if (getMove(board, row, col, direction) == -1)
        {
            printf("Invalid move.\n");
            continue;
        }

        if (board.player == 0)
        {
            board.player = 1;
        }
        else
        {
            board.player = 0;
        }

        printf("Player %d made a move.\n", board.player);
        printBoard(board);
    }
    return 0;
}

void printBoard(struct Board board)
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("%d ", board.board[i][j]);
        }
        printf("\n");
    }
    printf("\n");
}

void printMove(struct Board board, int row, int col, int direction)
{
    int i, j, flag = 0;

    for (i = 0; i < BOARD_SIZE; i++)
    {
        if (board.board[i][col] == 0)
        {
            for (j = 0; j < BOARD_SIZE; j++)
            {
                if (board.board[i][j] == 0)
                {
                    board.board[i][j] = board.player;
                    flag = 1;
                    break;
                }
            }
        }
    }

    if (flag)
    {
        for (i = 0; i < BOARD_SIZE; i++)
        {
            for (j = 0; j < BOARD_SIZE; j++)
            {
                if (board.board[j][i] == 0)
                {
                    board.board[j][i] = board.player;
                    flag = 1;
                    break;
                }
            }
        }
    }

    if (flag)
    {
        if (direction == 1)
        {
            for (i = 0; i < BOARD_SIZE; i++)
            {
                if (board.board[i][col] == 0)
                {
                    for (j = 0; j < BOARD_SIZE; j++)
                    {
                        if (board.board[i][j] == 0)
                        {
                            board.board[i][j] = board.player;
                            flag = 1;
                            break;
                        }
                    }
                }
            }
        }
        else
        {
            for (i = 0; i < BOARD_SIZE; i++)
            {
                if (board.board[i][col] == 0)
                {
                    for (j = 0; j < BOARD_SIZE; j++)
                    {
                        if (board.board[j][i] == 0)
                        {
                            board.board[j][i] = board.player;
                            flag = 1;
                            break;
                        }
                    }
                }
            }
        }
    }

    if (flag)
    {
        printf("Row: %d, Column: %d, Direction: %d\n", row, col, direction);
    }
}

int getMove(struct Board board, int row, int col, int direction)
{
    int flag = 0;

    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board.board[i][col] == 0)
        {
            for (int j = 0; j < BOARD_SIZE; j++)
            {
                if (board.board[i][j] == 0)
                {
                    board.board[i][j] = board.player;
                    flag = 1;
                    break;
                }
            }
        }
    }

    if (flag)
    {
        if (direction == 1)
        {
            for (int i = 0; i < BOARD_SIZE; i++)
            {
                if (board.board[i][col] == 0)
                {
                    for (int j = 0; j < BOARD_SIZE; j++)
                    {
                        if (board.board[i][j] == 0)
                        {
                            board.board[i][j] = board.player;
                            flag = 1;
                            break;
                        }
                    }
                }
            }
        }
        else
        {
            for (int i = 0; i < BOARD_SIZE; i++)
            {
                if (board.board[i][col] == 0)
                {
                    for (int j = 0; j < BOARD_SIZE; j++)
                    {
                        if (board.board[j][i] == 0)
                        {
                            board.board[j][i] = board.player;
                            flag = 1;
                            break;
                        }
                    }
                }
            }
        }
    }

    if (flag)
    {
        return 1;
    }

    return -1;
}