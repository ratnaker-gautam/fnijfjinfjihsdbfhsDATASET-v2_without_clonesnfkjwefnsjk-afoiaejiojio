//Gemma-7B DATASET v1.0 Category: Game ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    srand(time(NULL));
    int n = rand() % 10 + 1;
    int i, j, k, l, m, score = 0, highscore = 0;
    char board[n][n];

    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            board[i][j] = ' ';
        }
    }

    board[rand() % n][rand() % n] = 'X';

    printf("Welcome to the Game of Life!\n");
    printf("-------------------\n");

    while (score < highscore)
    {
        printf("Enter move (x,y): ");
        scanf("%d %d", &k, &l);

        if (board[k][l] == ' ' && k >= 0 && k < n && l >= 0 && l < n)
        {
            board[k][l] = 'X';
            score++;

            for (m = 0; m < n; m++)
            {
                for (i = 0; i < n; i++)
                {
                    printf("%c ", board[m][i]);
                }

                printf("\n");
            }

            if (score > highscore)
            {
                highscore = score;
            }

            printf("Your score: %d\n", score);
            printf("High score: %d\n", highscore);
        }
        else
        {
            printf("Invalid move. Please try again.\n");
        }
    }

    printf("Thank you for playing. Game Over!\n");

    return 0;
}