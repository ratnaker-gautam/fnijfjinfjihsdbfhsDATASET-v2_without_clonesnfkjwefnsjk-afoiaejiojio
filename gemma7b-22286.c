//Gemma-7B DATASET v1.0 Category: Table Game ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("Welcome to the future of table games, my dear!");

    // Declare variables
    int board[5][5] = {{0, 0, 1, 0, 0},
                              {0, 1, 1, 0, 0},
                              {1, 1, 1, 0, 0},
                              {0, 1, 1, 0, 0},
                              {0, 0, 0, 0, 1}};

    int player_1_move, player_2_move;

    // Loop until one player wins or it's a draw
    while (1)
    {
        // Get the player 1's move
        printf("Enter your move, Player 1 (x, y): ");
        scanf("%d %d", &player_1_move, &player_1_move);

        // Validate the move
        if (board[player_1_move][player_1_move] == 0)
        {
            printf("Invalid move, try again.\n");
            continue;
        }

        // Mark the move as taken
        board[player_1_move][player_1_move] = 2;

        // Get the player 2's move
        printf("Enter your move, Player 2 (x, y): ");
        scanf("%d %d", &player_2_move, &player_2_move);

        // Validate the move
        if (board[player_2_move][player_2_move] == 0)
        {
            printf("Invalid move, try again.\n");
            continue;
        }

        // Mark the move as taken
        board[player_2_move][player_2_move] = 2;

        // Check if the player 1 won
        if (board[player_1_move][player_1_move] == 3)
        {
            printf("Congratulations, Player 1, you won!\n");
            break;
        }

        // Check if the player 2 won
        if (board[player_2_move][player_2_move] == 3)
        {
            printf("Congratulations, Player 2, you won!\n");
            break;
        }

        // If there are no more moves, it's a draw
        if (board[4][4] == 0)
        {
            printf("It's a draw!\n");
            break;
        }
    }

    // Print the game board
    for (int r = 0; r < 5; r++)
    {
        for (int c = 0; c < 5; c++)
        {
            printf("%d ", board[r][c]);
        }
        printf("\n");
    }

    return 0;
}