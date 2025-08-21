//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int n, i, j, flag = 0;
    int matrix[10][10], matrix_copy[10][10];
    int turn;

    // initialize matrix
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            matrix[i][j] = rand() % 2 + 1;
            matrix_copy[i][j] = matrix[i][j];
        }
    }

    // display the initial matrix
    printf("Initial Matrix:\n");
    for (i = 0; i < 10; i++)
    {
        for (j = 0; j < 10; j++)
        {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }

    // game loop
    while (flag!= 1)
    {
        // ask for user input
        printf("Enter your turn: 1 for 'X' or 2 for 'O': ");
        scanf("%d", &turn);

        // display current matrix
        printf("Current Matrix:\n");
        for (i = 0; i < 10; i++)
        {
            for (j = 0; j < 10; j++)
            {
                printf("%d ", matrix[i][j]);
            }
            printf("\n");
        }

        // check if game is over
        if (turn == 1)
        {
            // find empty spot
            for (i = 0; i < 10; i++)
            {
                for (j = 0; j < 10; j++)
                {
                    if (matrix[i][j] == 0)
                    {
                        matrix_copy[i][j] = turn;
                        flag = 1;
                        break;
                    }
                }
            }
        }
        else
        {
            // find empty spot
            for (i = 0; i < 10; i++)
            {
                for (j = 0; j < 10; j++)
                {
                    if (matrix[i][j] == 0)
                    {
                        matrix_copy[i][j] = turn;
                        flag = 1;
                        break;
                    }
                }
            }
        }

        // display updated matrix
        printf("Updated Matrix:\n");
        for (i = 0; i < 10; i++)
        {
            for (j = 0; j < 10; j++)
            {
                printf("%d ", matrix[i][j]);
            }
            printf("\n");
        }

        // check if someone has won
        if (flag == 1)
        {
            int win = 0;
            for (i = 0; i < 10; i++)
            {
                for (j = 0; j < 10; j++)
                {
                    if (matrix_copy[i][j] == matrix[i][j])
                    {
                        win = 1;
                        break;
                    }
                }
                if (win == 1)
                {
                    break;
                }
            }
            if (win == 1)
            {
                printf("Congratulations! You have won the game!\n");
            }
            else
            {
                printf("Game is still going on!\n");
            }
            break;
        }
    }

    return 0;
}