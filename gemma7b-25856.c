//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

void draw_board(int **board, int size)
{
    for (int r = 0; r < size; r++)
    {
        for (int c = 0; c < size; c++)
        {
            printf("%c ", board[r][c] == 0 ? '.' : board[r][c] == 1 ? 'X' : 'O');
        }
        printf("\n");
    }
}

int main()
{
    int size = 5;
    int **board = (int**)malloc(size * sizeof(int*));
    for (int r = 0; r < size; r++)
    {
        board[r] = (int*)malloc(size * sizeof(int));
    }

    // Initialize the board
    for (int r = 0; r < size; r++)
    {
        for (int c = 0; c < size; c++)
        {
            board[r][c] = 0;
        }
    }

    // Play the game
    int game_over = 0;
    while (!game_over)
    {
        // Get the player's move
        int row, column;
        printf("Enter row and column: ");
        scanf("%d %d", &row, &column);

        // Check if the move is valid
        if (row < 0 || row >= size || column < 0 || column >= size)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Place the player's piece on the board
        board[row][column] = 1;

        // Check if the player has won or if the board is full
        game_over = check_win(board, size) || board[size - 1][size - 1] == 1;

        // Draw the board
        draw_board(board, size);
    }

    // Free the memory
    for (int r = 0; r < size; r++)
    {
        free(board[r]);
    }
    free(board);

    return 0;
}

int check_win(int **board, int size)
{
    // Check rows
    for (int r = 0; r < size; r++)
    {
        if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] == board[r][3] && board[r][0] == board[r][4])
        {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < size; c++)
    {
        if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] == board[3][c] && board[0][c] == board[4][c])
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == board[3][3] && board[0][0] == board[4][4])
    {
        return 1;
    }

    // Check for a draw
    if (board[size - 1][size - 1] == 1)
    {
        return 2;
    }

    return 0;
}