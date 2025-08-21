//Gemma-7B DATASET v1.0 Category: Bingo Simulator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    system("clear");
    srand(time(NULL));

    // Create a 5x5 Bingo Card
    int bingo_card[25] = {0};
    for(int i = 0; i < 25; i++)
    {
        bingo_card[i] = rand() % 90 + 1;
    }

    // Print the Bingo Card
    for(int i = 0; i < 5; i++)
    {
        for(int j = 0; j < 5; j++)
        {
            printf("%3d ", bingo_card[i * 5 + j]);
        }
        printf("\n");
    }

    // Draw a Ball
    int ball_number = rand() % 90 + 1;

    // Check if the Ball Number is on the Bingo Card
    int is_bingo = 0;
    for(int i = 0; i < 25; i++)
    {
        if(bingo_card[i] == ball_number)
        {
            bingo_card[i] = -1;
            is_bingo = 1;
        }
    }

    // Print the Ball Number
    printf("Ball Number: %d\n", ball_number);

    // Check if Bingo
    if(is_bingo)
    {
        printf("Bingo!\n");
    }

    return 0;
}