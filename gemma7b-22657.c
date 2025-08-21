//Gemma-7B DATASET v1.0 Category: Table Game ; Style: active
#include <stdio.h>
#include <stdlib.h>

void play_game()
{
    int player_1_score = 0;
    int player_2_score = 0;
    int current_score = 0;
    char current_player = 'A';

    // Loop until one player reaches a score of 10
    while (player_1_score < 10 && player_2_score < 10)
    {
        // Get the player's input
        int input = getchar();

        // Check if the input is a number
        if (input >= '0' && input <= '9')
        {
            // Convert the input to an integer
            int number = input - '0';

            // Add the number to the current score
            current_score += number;

            // Update the current player's score
            if (current_player == 'A')
            {
                player_1_score = current_score;
            }
            else
            {
                player_2_score = current_score;
            }

            // Print the current score
            printf("Current score: %d\n", current_score);
        }
        else
        {
            // Print an error message
            printf("Invalid input.\n");
        }

        // Switch the current player
        current_player = (current_player == 'A') ? 'B' : 'A';
    }

    // Print the winner
    printf("Winner: %c\n", (player_1_score >= 10) ? 'A' : 'B');
}

int main()
{
    play_game();

    return 0;
}