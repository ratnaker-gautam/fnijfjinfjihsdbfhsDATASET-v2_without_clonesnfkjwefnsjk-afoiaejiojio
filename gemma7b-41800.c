//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int player_1_health = 100;
    int player_2_health = 100;
    char turn = 'A';

    // Game loop
    while (player_1_health > 0 && player_2_health > 0)
    {
        // Get player input
        char input = getchar();

        // Check if player input is valid
        if (input != 'A' && input != 'B')
        {
            printf("Invalid input.\n");
            continue;
        }

        // Determine what action to take based on player input
        switch (input)
        {
            case 'A':
                // Player 1 attacks
                player_2_health -= 20;
                printf("Player 1 attacks.\n");
                break;
            case 'B':
                // Player 2 attacks
                player_1_health -= 20;
                printf("Player 2 attacks.\n");
                break;
        }

        // Check if player 1 is still alive
        if (player_1_health <= 0)
        {
            printf("Player 1 is dead.\n");
            break;
        }

        // Check if player 2 is still alive
        if (player_2_health <= 0)
        {
            printf("Player 2 is dead.\n");
            break;
        }

        // Switch turns
        turn = (turn == 'A') ? 'B' : 'A';
    }

    // Game over message
    printf("Game over.\n");

    return 0;
}