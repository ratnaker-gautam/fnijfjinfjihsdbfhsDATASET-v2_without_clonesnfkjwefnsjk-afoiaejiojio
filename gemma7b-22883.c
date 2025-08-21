//Gemma-7B DATASET v1.0 Category: Text-Based Adventure Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Character creation
    char name[20];
    printf("What is your name, traveler? ");
    scanf("%s", name);

    // Setting the stage
    int location = 1;
    char map[10][20] = {
        {'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A'},
        {'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A', 'A'}
    };

    // The adventure begins
    while (1)
    {
        // Displaying the surroundings
        switch (location)
        {
            case 1:
                printf("You are in a quaint village nestled amidst towering cliffs.\n");
                break;
            case 2:
                printf("You have reached a mystical temple shrouded in mystery.\n");
                break;
            default:
                printf("Error: invalid location.\n");
                break;
        }

        // Menu options
        printf("What would you like to do? (A) Explore, (B) Battle, (C) Cast a spell: ");

        // Reading input
        char choice[20];
        scanf("%s", choice);

        // Processing choices
        switch (choice[0])
        {
            case 'a':
            case 'A':
                // Exploring the surroundings
                switch (location)
                {
                    case 1:
                        printf("You wander through the village, encountering friendly villagers and hidden treasures.\n");
                        break;
                    case 2:
                        printf("You explore the temple, uncovering ancient secrets and facing formidable guardians.\n");
                        break;
                    default:
                        printf("Error: invalid exploration.\n");
                        break;
                }
                break;
            case 'b':
            case 'B':
                // Battling enemies
                printf("You challenge a fierce monster, engaging in a thrilling battle.\n");
                break;
            case 'c':
            case 'C':
                // Casting spells
                printf("You invoke ancient magic, unleashing powerful spells against your foes.\n");
                break;
            default:
                printf("Error: invalid choice.\n");
                break;
        }

        // Checking for game end
        if (location == 2 && map[location][0] == 'E')
        {
            printf("Congratulations, %s! You have completed your journey.\n", name);
            break;
        }

        // Moving to next location
        location++;
    }

    return 0;
}