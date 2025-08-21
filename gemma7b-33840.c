//Gemma-7B DATASET v1.0 Category: Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int main()
{
    int i, j, k, red, blue, game_on = 1;
    char team, choice;

    // Create two teams of players
    char red_team[MAX] = {'R', 'A', 'C', 'H', 'N', 'A', 'L', 'Y', 'T', 'A'};
    char blue_team[MAX] = {'B', 'L', 'U', 'C', 'H', 'A', 'N', 'T', 'H', 'A'};

    // Initialize the number of players for each team
    int num_red = 10;
    int num_blue = 10;

    // Game loop
    while (game_on)
    {
        // Get the team and choice of the player
        team = getchar();
        choice = getchar();

        // Check if the player is on the correct team
        if (team == red_team[0] || team == blue_team[0])
        {
            // Check if the player has already made a choice
            if (red == 0 && blue == 0)
            {
                // Assign the player a number
                red = 1;
                blue = 2;
            }
            else
            {
                // Game over
                game_on = 0;
            }
        }
        else
        {
            // Invalid team selection
            printf("Invalid team selection.\n");
        }
    }

    // Game over message
    printf("Game over.\n");

    return 0;
}