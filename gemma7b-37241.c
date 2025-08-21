//Gemma-7B DATASET v1.0 Category: Game ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n, i, j, k, l, m, score = 0, highscore = 0, board[10][10] = {0};

    // Game setup
    n = 10;
    m = 10;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            board[i][j] = 0;
        }
    }

    // Player's turn
    board[5][5] = 1;
    board[6][6] = 1;

    // Enemy's turn
    board[2][2] = 2;
    board[3][3] = 2;

    // Check if the player won
    for (k = 0; k < n; k++)
    {
        for (l = 0; l < m; l++)
        {
            if (board[k][l] == 1 && (board[k][l] == board[k][l-1] || board[k][l] == board[k-1][l] || board[k][l] == board[k-1][l-1]))
            {
                score = 1;
            }
        }
    }

    // Check if the player lost
    if (score == 0)
    {
        score = 2;
    }

    // Update highscore if necessary
    if (score > highscore)
    {
        highscore = score;
    }

    // Game over
    printf("Game over! Your score: %d, Highscore: %d\n", score, highscore);

    return 0;
}