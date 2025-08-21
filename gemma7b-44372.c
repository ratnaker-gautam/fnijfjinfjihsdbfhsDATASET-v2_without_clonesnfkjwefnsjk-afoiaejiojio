//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOULS 5

typedef struct Ghost {
    char name[20];
    int room;
    int state;
} Ghost;

Ghost ghosts[MAX_GHOULS] = {
    {"Mr. Bartholomew", 1, 0},
    {"Mrs. Abigail", 2, 1},
    {"The Bloody Bride", 3, 2},
    {"The Dancing Demon", 4, 3},
    {"The Silent Spirit", 5, 4}
};

int main()
{
    int i, j, r, chosen_room, num_ghosts = 0;

    srand(time(NULL));

    // Display the haunted house
    printf("Welcome to the Haunted House of Thornfield Manor...\n");
    printf("----------------------------------------\n");

    // Count the number of ghosts in the chosen room
    for (i = 0; i < MAX_GHOULS; i++)
    {
        if (ghosts[i].room == chosen_room)
        {
            num_ghosts++;
        }
    }

    // Create the ghostly encounter
    switch (num_ghosts)
    {
        case 0:
            printf("There are no ghosts in this room.\n");
            break;
        case 1:
            printf("You sense the presence of a lone ghost.\n");
            break;
        case 2:
            printf("Two ghostly figures appear before you.\n");
            break;
        case 3:
            printf("Three ghostly voices whisper secrets in your ear.\n");
            break;
        case 4:
            printf("The walls shake as the ghosts dance around you.\n");
            break;
        case 5:
            printf("The house erupts in flames, and you are consumed by terror.\n");
            break;
    }

    // Play sound effects
    for (j = 0; j < num_ghosts; j++)
    {
        r = rand() % 3;
        switch (r)
        {
            case 0:
                printf("Screams\n");
                break;
            case 1:
                printf("Whispers\n");
                break;
            case 2:
                printf("Footsteps\n");
                break;
        }
    }

    // Fade out
    printf("The sound of your own breathing echoes through the halls...\n");
    printf("You are alone... or are you?\n");

    return 0;
}