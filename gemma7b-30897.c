//Gemma-7B DATASET v1.0 Category: Game of Life ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int board[20][20] = {{0}};
    int i, j, k, l, r, c, generation = 0;
    char game_of_life_symbol = 'O';

    // Initialize the board
    for (i = 0; i < 20; i++)
    {
        for (j = 0; j < 20; j++)
        {
            board[i][j] = 0;
        }
    }

    // Set some initial cells to 'O'
    board[10][10] = board[10][11] = board[10][12] = board[11][10] = board[11][11] = board[11][12] = 1;

    // Game loop
    while (1)
    {
        generation++;

        // Calculate the next generation
        for (k = 0; k < 20; k++)
        {
            for (l = 0; l < 20; l++)
            {
                c = 0;
                r = -1;
                while (r++ < 3)
                {
                    if (board[k - 1][l] == game_of_life_symbol)
                        c++;
                    if (board[k + 1][l] == game_of_life_symbol)
                        c++;
                    if (board[k][l - 1] == game_of_life_symbol)
                        c++;
                    if (board[k][l + 1] == game_of_life_symbol)
                        c++;
                }

                if (board[k][l] == game_of_life_symbol && (c == 2 || c == 3))
                    board[k][l] = 1;
                else if (board[k][l] == 0 && c == 3)
                    board[k][l] = 1;
            }
        }

        // Print the board
        for (i = 0; i < 20; i++)
        {
            for (j = 0; j < 20; j++)
            {
                printf("%c ", board[i][j] == 1 ? game_of_life_symbol : '.');
            }
            printf("\n");
        }

        // Check if the game is over
        if (generation == 10)
            break;
    }

    return 0;
}