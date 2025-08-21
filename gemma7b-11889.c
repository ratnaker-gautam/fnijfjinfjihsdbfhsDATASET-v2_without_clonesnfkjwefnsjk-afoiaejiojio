//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: beginner-friendly
#include <stdio.h>

int main()
{
    // Define the number of players
    int num_players = 2;

    // Allocate memory for the game board
    int *board = malloc(num_players * 3);

    // Initialize the game board
    for (int i = 0; i < num_players; i++)
    {
        board[i] = 0;
    }

    // Play the game
    int game_over = 0;
    while (!game_over)
    {
        // Get the player's move
        int move = 0;
        printf("Enter your move (1-3): ");
        scanf("%d", &move);

        // Validate the move
        if (move < 1 || move > 3)
        {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Make the move
        board[move - 1] = 1;

        // Check if the game is over
        game_over = check_game_over(board, num_players);

        // Print the game board
        print_board(board, num_players);

        // Pause the game
        printf("Press any key to continue...");
        getchar();
    }

    // Free the game board memory
    free(board);

    // Return 0
    return 0;
}

int check_game_over(int *board, int num_players)
{
    // Check if any player has won
    for (int i = 0; i < num_players; i++)
    {
        if (board[i] == 3)
        {
            return 1;
        }
    }

    // Check if the board is full
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < num_players; j++)
        {
            if (board[j] == 0)
            {
                return 0;
            }
        }
    }

    // If all else fails, the game is a draw
    return 2;
}

void print_board(int *board, int num_players)
{
    // Print the game board
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < num_players; j++)
        {
            printf("%d ", board[j] * 3 + i + 1);
        }
        printf("\n");
    }
}