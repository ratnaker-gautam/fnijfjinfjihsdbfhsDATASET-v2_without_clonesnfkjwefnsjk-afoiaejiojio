//Gemma-7B DATASET v1.0 Category: Tic Tac Toe AI ; Style: multivariable
#include <stdlib.h>
#include <time.h>

int main()
{
    int board[3][3] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    int player = 1;
    int move = 0;

    // Seed the random number generator
    srand(time(NULL));

    // Loop until the game is over
    while (move < 9)
    {
        // Get the player's move
        int x = rand() % 3;
        int y = rand() % 3;

        // If the move is valid, make it
        if (board[x][y] == 0)
        {
            board[x][y] = player;
            move++;
        }
    }

    // Print the board
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            printf("%d ", board[i][j]);
        }
        printf("\n");
    }

    // Check if the player won
    if (board[0][0] == player || board[0][1] == player || board[0][2] == player ||
        board[1][0] == player || board[1][1] == player || board[1][2] == player ||
        board[2][0] == player || board[2][1] == player || board[2][2] == player)
    {
        printf("Player %d won!", player);
    }
    else
    {
        printf("It's a draw!");
    }

    return 0;
}