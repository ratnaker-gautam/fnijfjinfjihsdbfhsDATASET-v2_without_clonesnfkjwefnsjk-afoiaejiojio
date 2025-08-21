//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

void main()
{
    char board[3][3] = {{'.', '.', '.'},
                              {'.', 'O', '.'},
                              {'.', '.', '.'}};

    char turn = 'X';

    // Game Loop
    while (!winner(board) && !is_board_full(board))
    {
        // Get user move
        int row, col;
        printf("Enter row (0-2): ");
        scanf("%d", &row);
        printf("Enter column (0-2): ");
        scanf("%d", &col);

        // Validate move
        if (!valid_move(board, row, col))
        {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Place piece on board
        board[row][col] = turn;

        // Switch turns
        turn = (turn == 'X') ? 'O' : 'X';
    }

    // Game Over
    if (winner(board))
    {
        printf("Congratulations! You won!\n");
    }
    else if (is_board_full(board))
    {
        printf("It's a draw.\n");
    }
    else
    {
        printf("Error. Something went wrong.\n");
    }

    return 0;
}

// Helper functions
int winner(char **board)
{
    // Check rows
    for (int r = 0; r < 3; r++)
    {
        if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] != '.')
        {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < 3; c++)
    {
        if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] != '.')
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != '.')
    {
        return 1;
    }

    // No winner, so return 0
    return 0;
}

int is_board_full(char **board)
{
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            if (board[r][c] == '.')
            {
                return 0;
            }
        }
    }

    // Board is full, so return 1
    return 1;
}

int valid_move(char **board, int row, int col)
{
    // Validate row
    if (row < 0 || row >= 3)
    {
        return 0;
    }

    // Validate column
    if (col < 0 || col >= 3)
    {
        return 0;
    }

    // Validate move
    if (board[row][col] != '.')
    {
        return 0;
    }

    // Move is valid, so return 1
    return 1;
}