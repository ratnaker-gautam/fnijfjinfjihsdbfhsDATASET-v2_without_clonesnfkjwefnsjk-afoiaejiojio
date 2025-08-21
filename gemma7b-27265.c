//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

int main()
{
    char team1[20] = "Montague";
    char team2[20] = "Capulet";
    int team1_points = 0;
    int team2_points = 0;

    // Game Loop
    while (team1_points < 10 && team2_points < 10)
    {
        // Display Teams and Points
        printf("---------------------------------------------------------\n");
        printf("Team: %s Points: %d\n", team1, team1_points);
        printf("Team: %s Points: %d\n", team2, team2_points);
        printf("---------------------------------------------------------\n");

        // Choose an action
        int action = rand() % 3;

        // Action 1: Score a point
        if (action == 0)
        {
            team1_points++;
            printf("Montague scored a point!\n");
        }

        // Action 2: Steal a point
        else if (action == 1)
        {
            if (team2_points > 0)
            {
                team2_points--;
                printf("Montague stole a point from Capulet!\n");
            }
            else
            {
                printf("No points to steal!\n");
            }
        }

        // Action 3: Challenge
        else if (action == 2)
        {
            int challenge = rand() % 2;

            // Challenge Success
            if (challenge == 0)
            {
                team2_points++;
                printf("Montague challenged Capulet and won a point!\n");
            }

            // Challenge Failure
            else
            {
                printf("Montague challenged Capulet, but failed!\n");
            }
        }

        // Pause for a moment
        sleep(1);
    }

    // Game Over
    printf("---------------------------------------------------------\n");
    printf("Game Over! The winner is: ");
    if (team1_points > team2_points)
    {
        printf("%s\n", team1);
    }
    else
    {
        printf("%s\n", team2);
    }
    printf("---------------------------------------------------------\n");

    return 0;
}