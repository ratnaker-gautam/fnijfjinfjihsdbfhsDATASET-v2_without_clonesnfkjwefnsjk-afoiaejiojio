//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int board[6][6] = {{0, 0, 0, 0, 0, 0},
                              {0, 0, 1, 0, 0, 0},
                              {0, 0, 1, 0, 1, 0},
                              {0, 0, 0, 1, 0, 0},
                              {0, 0, 1, 0, 1, 0},
                              {0, 0, 0, 0, 0, 1}};

    int player_1_color = 1;
    int player_2_color = 2;
    int current_player = player_1_color;

    char move;

    // Game Loop
    while (!board[2][2] && board[3][2] && board[2][3] && board[3][3])
    {
        // Display the board
        system("cls");
        for (int r = 0; r < 6; r++)
        {
            for (int c = 0; c < 6; c++)
            {
                printf("%d ", board[r][c]);
            }
            printf("\n");
        }

        // Get the move
        printf("Enter your move (e.g. e3): ");
        scanf(" %c", &move);

        // Validate the move
        if (move < 'a' || move > 'f')
        {
            printf("Invalid move.\n");
            continue;
        }

        // Make the move
        switch (move)
        {
            case 'a':
                board[0][0] = current_player;
                break;
            case 'b':
                board[0][1] = current_player;
                break;
            case 'c':
                board[0][2] = current_player;
                break;
            case 'd':
                board[0][3] = current_player;
                break;
            case 'e':
                board[0][4] = current_player;
                break;
            case 'f':
                board[0][5] = current_player;
                break;
        }

        // Switch to the next player
        current_player = (current_player == player_1_color) ? player_2_color : player_1_color;
    }

    // Game Over
    system("cls");
    printf("Game Over!\n");
    printf("The winner is: ");
    printf(current_player == player_1_color ? "Player 1" : "Player 2");

    return 0;
}