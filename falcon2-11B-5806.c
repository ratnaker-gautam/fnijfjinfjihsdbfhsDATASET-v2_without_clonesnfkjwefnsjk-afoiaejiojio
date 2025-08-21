//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10
#define M 10

int main()
{
    int i, j, n, m, x, y;
    int matrix[N][M];
    int guess[N][M];
    int moves;

    printf("Memory Game \n");
    printf("Welcome to the memory game! You have %d seconds to find matching pairs of cards. \n", 10);

    srand(time(0));

    for (i = 0; i < N; i++)
    {
        for (j = 0; j < M; j++)
        {
            x = rand() % (M - 1) + 1;
            y = rand() % (N - 1) + 1;
            if (x == y)
            {
                continue;
            }
            matrix[x][j] = 1;
            guess[x][j] = 0;
        }
    }

    printf("You have %d seconds to find matching pairs of cards. \n", 10);
    printf("Your guess is: \n");
    printf("---------------------\n");

    for (i = 0; i < N; i++)
    {
        for (j = 0; j < M; j++)
        {
            if (matrix[i][j] == 1)
            {
                printf("%d ", i + 1);
            }
            else if (guess[i][j] == 1)
            {
                printf("* ");
            }
            else
            {
                printf("   ");
            }
        }
        printf("\n");
    }
    printf("---------------------\n");

    for (i = 0; i < N; i++)
    {
        for (j = 0; j < M; j++)
        {
            printf("%d ", guess[i][j]);
        }
        printf("\n");
    }

    printf("---------------------\n");

    printf("Time's up!\n");
    printf("Your final guess is: \n");
    printf("---------------------\n");

    for (i = 0; i < N; i++)
    {
        for (j = 0; j < M; j++)
        {
            if (guess[i][j] == 1)
            {
                printf("* ");
            }
            else
            {
                printf("%d ", i + 1);
            }
        }
        printf("\n");
    }
    printf("---------------------\n");

    for (i = 0; i < N; i++)
    {
        for (j = 0; j < M; j++)
        {
            if (matrix[i][j] == 1)
            {
                printf("%d ", i + 1);
            }
            else if (guess[i][j] == 1)
            {
                printf("* ");
            }
            else
            {
                printf("   ");
            }
        }
        printf("\n");
    }
    printf("---------------------\n");

    moves = 0;
    for (i = 0; i < N; i++)
    {
        for (j = 0; j < M; j++)
        {
            if (matrix[i][j] == 1 && guess[i][j] == 0)
            {
                moves++;
                guess[i][j] = 1;
                printf("You guessed %d %d correctly! \n", i + 1, j + 1);
            }
            else if (matrix[i][j] == 0 && guess[i][j] == 1)
            {
                moves++;
                printf("Oops! You guessed %d %d incorrectly. \n", i + 1, j + 1);
                guess[i][j] = 0;
            }
        }
    }

    printf("You made %d moves. \n", moves);

    return 0;
}