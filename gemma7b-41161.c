//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Define the game board
    int board[3][3] = {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}};

    // Define the player's move
    int move_row, move_col;

    // Initialize the game state
    int game_state = 0;

    // Loop until the game is over
    while (game_state == 0)
    {
        // Get the player's move
        printf("Enter row: ");
        scanf("%d", &move_row);

        printf("Enter column: ");
        scanf("%d", &move_col);

        // Check if the move is valid
        if (move_row < 0 || move_row >= 3)
        {
            printf("Invalid move.\n");
            continue;
        }

        if (move_col < 0 || move_col >= 3)
        {
            printf("Invalid move.\n");
            continue;
        }

        // Place the player's mark on the board
        board[move_row][move_col] = 1;

        // Check if the player has won
        game_state = check_win(board);

        // If there is no winner, draw the board
        if (game_state == 0)
        {
            draw_board(board);
        }
    }

    // End the game
    printf("Game over.\n");

    return 0;
}

// Function to check if the player has won
int check_win(int **board)
{
    // Check rows
    for (int r = 0; r < 3; r++)
    {
        if (board[r][0] == board[r][1] && board[r][0] == board[r][2] && board[r][0] != 0)
        {
            return board[r][0];
        }
    }

    // Check columns
    for (int c = 0; c < 3; c++)
    {
        if (board[0][c] == board[1][c] && board[0][c] == board[2][c] && board[0][c] != 0)
        {
            return board[0][c];
        }
    }

    // Check diagonals
    if (board[0][0] == board[1][1] && board[0][0] == board[2][2] && board[0][0] != 0)
    {
        return board[0][0];
    }

    // If there is no winner, return 0
    return 0;
}

// Function to draw the game board
void draw_board(int **board)
{
    for (int r = 0; r < 3; r++)
    {
        for (int c = 0; c < 3; c++)
        {
            printf("%d ", board[r][c]);
        }

        printf("\n");
    }
}