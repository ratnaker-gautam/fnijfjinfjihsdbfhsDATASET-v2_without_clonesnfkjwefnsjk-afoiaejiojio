//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int choice, board[6][6] = {{0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0},
                              {0, 0, 0, 0, 0, 0}};

    char player = 'X';

    // Game Loop
    while (!board[2][2] && board[3][2] && board[2][3])
    {
        // Display Board
        system("clear");
        for (int r = 0; r < 6; r++)
        {
            for (int c = 0; c < 6; c++)
            {
                printf("%c ", board[r][c]);
            }
            printf("\n");
        }

        // Get Player Move
        printf("Enter move (e.g. 1-6, 1-6): ");
        scanf("%d-%d", &choice);

        // Validate Move
        if (choice < 1 || choice > 6)
        {
            printf("Invalid move. Please try again.\n");
            continue;
        }

        // Place Mark
        int row = choice / 6;
        int col = choice % 6;
        board[row][col] = player;

        // Switch Player
        player = (player == 'X') ? 'O' : 'X';
    }

    // Game Over
    system("clear");
    printf("Game Over! %c won!", board[2][2] == player ? player : 'O');

    return 0;
}