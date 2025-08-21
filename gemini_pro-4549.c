//GEMINI-pro DATASET v1.0 Category: Tic Tac Toe AI ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define BOARD_SIZE 3

char board[BOARD_SIZE][BOARD_SIZE];
int playerTurn = 1; // 1 for player 1, 2 for player 2
int movesMade = 0;

void initializeBoard()
{
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            board[i][j] = ' ';
        }
    }
}

void printBoard()
{
    printf("  0 1 2\n");
    printf("-------\n");
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        printf("%d ", i);
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            printf("| %c ", board[i][j]);
        }
        printf("|\n-------\n");
    }
}

bool isMoveValid(int row, int col)
{
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE && board[row][col] == ' ';
}

void makeMove(int row, int col)
{
    if (playerTurn == 1)
    {
        board[row][col] = 'X';
    }
    else
    {
        board[row][col] = 'O';
    }
    movesMade++;
}

int checkWin()
{
    // Check rows
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2] && board[i][0] != ' ')
        {
            return playerTurn;
        }
    }

    // Check columns
    for (int j = 0; j < BOARD_SIZE; j++)
    {
        if (board[0][j] == board[1][j] && board[1][j] == board[2][j] && board[0][j] != ' ')
        {
            return playerTurn;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' ')
    {
        return playerTurn;
    }
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' ')
    {
        return playerTurn;
    }

    return 0; // No winner yet
}

int minimax(int depth, bool maximizingPlayer)
{
    int bestScore;
    if (maximizingPlayer)
    {
        bestScore = -1000;
    }
    else
    {
        bestScore = 1000;
    }

    int winner = checkWin();
    if (winner != 0)
    {
        if (winner == 1)
        {
            return -10;
        }
        else if (winner == 2)
        {
            return 10;
        }
        else
        {
            return 0;
        }
    }

    if (depth == 0)
    {
        return 0;
    }

    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (isMoveValid(i, j))
            {
                if (maximizingPlayer)
                {
                    makeMove(i, j);
                    int score = minimax(depth - 1, false);
                    if (score > bestScore)
                    {
                        bestScore = score;
                    }
                    board[i][j] = ' '; // Undo the move
                }
                else
                {
                    makeMove(i, j);
                    int score = minimax(depth - 1, true);
                    if (score < bestScore)
                    {
                        bestScore = score;
                    }
                    board[i][j] = ' '; // Undo the move
                }
            }
        }
    }

    return bestScore;
}

void getBestMove(int *row, int *col)
{
    int bestScore = -1000;
    for (int i = 0; i < BOARD_SIZE; i++)
    {
        for (int j = 0; j < BOARD_SIZE; j++)
        {
            if (isMoveValid(i, j))
            {
                makeMove(i, j);
                int score = minimax(2, false);
                board[i][j] = ' '; // Undo the move
                if (score > bestScore)
                {
                    bestScore = score;
                    *row = i;
                    *col = j;
                }
            }
        }
    }
}

int main()
{
    initializeBoard();
    printBoard();

    while (movesMade < BOARD_SIZE * BOARD_SIZE)
    {
        int row, col;
        if (playerTurn == 1)
        {
            printf("Player 1's turn (enter row and column): ");
            scanf("%d %d", &row, &col);
        }
        else
        {
            getBestMove(&row, &col);
        }

        if (isMoveValid(row, col))
        {
            makeMove(row, col);
            movesMade++;
            printBoard();
        }
        else
        {
            printf("Invalid move! Try again.\n");
        }

        int winner = checkWin();
        if (winner != 0)
        {
            if (winner == 1)
            {
                printf("Player 1 wins!\n");
            }
            else if (winner == 2)
            {
                printf("Player 2 wins!\n");
            }
            else
            {
                printf("Draw!\n");
            }
            break;
        }

        playerTurn = 3 - playerTurn; // Switch player turn
    }

    return 0;
}