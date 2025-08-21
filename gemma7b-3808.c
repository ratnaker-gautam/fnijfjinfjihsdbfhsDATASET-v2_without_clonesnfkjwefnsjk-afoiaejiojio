//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int i, j, k, l, b[25] = {0}, p, score = 0;

    system("clear");

    // Generating random numbers for Bingo cards
    for(i = 0; i < 5; i++)
    {
        for(j = 0; j < 5; j++)
        {
            b[i * 5 + j] = rand() % 49 + 1;
        }
    }

    // Printing bingo cards
    for(i = 0; i < 5; i++)
    {
        for(j = 0; j < 5; j++)
        {
            printf("%d ", b[i * 5 + j]);
        }
        printf("\n");
    }

    // Checking for Bingo
    printf("Enter the number of the ball drawn: ");
    scanf("%d", &p);

    for(k = 0; k < 25; k++)
    {
        if(b[k] == p)
        {
            score++;
        }
    }

    // Displaying the result
    if(score == 5)
    {
        printf("Congratulations! You have won!");
    }
    else
    {
        printf("Sorry, you have not won.");
    }

    return 0;
}