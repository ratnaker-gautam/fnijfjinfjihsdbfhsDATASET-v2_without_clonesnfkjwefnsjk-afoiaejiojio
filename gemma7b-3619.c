//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int choice;
    char answer;

    // Haunted House Entrance
    printf("You hear the rusty squeak of a swinging blade and find yourself standing in front of a crumbling medieval tower. The air is thick with the scent of decay and anticipation.\n");

    // Choose a path
    printf("Please select a direction (N/S/E/W): ");
    scanf("%c", &answer);

    switch (answer)
    {
        case 'N':
            // Travel north
            printf("You cautiously move north and encounter a ghostly knight. His hollow eyes burn into you as he whispers threats and demands your surrender. Do you fight back or flee? (Y/N): ");
            scanf("%c", &answer);

            if (answer == 'Y')
            {
                printf("You engage in a fierce battle, but the knight's spectral power proves too strong. You are overcome with terror and flee into the night.\n");
            }
            else
            {
                printf("You flee in terror, leaving the knight to his ghostly peace. You hear him laughing as you disappear into the night.\n");
            }

            break;

        case 'S':
            // Travel south
            printf("You move south and find a hidden chamber. Inside, you encounter a bloodstained altar and a demonic creature chained to it. Do you attempt to free the creature or leave it to its fate? (Y/N): ");
            scanf("%c", &answer);

            if (answer == 'Y')
            {
                printf("You free the creature, but it turns on you and attacks. You fight back, but your strength is no match for its demonic power. You are consumed by the creature's fiery wrath.\n");
            }
            else
            {
                printf("You flee in terror, leaving the creature to its demise. You hear its screams echoing through the hall as you escape.\n");
            }

            break;

        case 'E':
            // Travel east
            printf("You move east and encounter a ghostly monk. He offers you a choice between two paths, one leading to a fiery pit and the other to a mysterious portal. Which path do you choose? (P/F): ");
            scanf("%c", &answer);

            if (answer == 'P')
            {
                printf("You choose the portal and are transported to a dimension of eternal torment. You are consumed by fire and agony, and your screams echo through the halls of the haunted house.\n");
            }
            else
            {
                printf("You choose the fiery pit and are consumed by its blaze. Your flesh burns, and your screams pierce through the night. You are a victim to the horrors of the haunted house.\n");
            }

            break;

        case 'W':
            // Travel west
            printf("You move west and encounter a ghostly spider. It spins its web around you, trapping you in its embrace. Do you try to escape or submit to its fate? (T/F): ");
            scanf("%c", &answer);

            if (answer == 'T')
            {
                printf("You struggle against the spider's hold, but it is too strong. It devours you whole, and your screams are swallowed by the silence.\n");
            }
            else
            {
                printf("You submit to the spider's will and become its captive. You are taken to a hidden chamber, where you are subjected to unimaginable horrors.\n");
            }

            break;
    }

    return 0;
}