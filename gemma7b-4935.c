//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    int board[3][3] = {{0, 0, 0},
                              {0, 0, 0},
                              {0, 0, 0}};

    int player = 1;
    int game_over = 0;

    // Game loop
    while (!game_over)
    {
        // Get player's move
        int row, col;
        printf("Enter row (1-3): ");
        scanf("%d", &row);
        printf("Enter column (1-3): ");
        scanf("%d", &col);

        // Check if move is valid
        if (board[row][col] != 0)
        {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Place piece on the board
        board[row][col] = player;

        // Check if player has won
        if (check_win(board, player) || draw(board))
        {
            game_over = 1;
        }

        // Switch player
        player = (player == 1) ? 2 : 1;
    }

    // Game over message
    printf("Game over! The winner is: ");
    printf((board[0][0] == player) ? "Player 1" : "Player 2");
    printf("\n");

    // Free memory
    free(board);

    return 0;
}

int check_win(int **board, int player)
{
    // Check rows
    for (int r = 0; r < 3; r++)
    {
        if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] == player)
        {
            return 1;
        }
    }

    // Check columns
    for (int c = 0; c < 3; c++)
    {
        if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] == player)
        {
            return 1;
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] == player)
    {
        return 1;
    }

    return 0;
}

int draw(int **board)
{
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            if (board[r][c] == 0)
            {
                return 0;
            }
        }
    }

    return 1;
}