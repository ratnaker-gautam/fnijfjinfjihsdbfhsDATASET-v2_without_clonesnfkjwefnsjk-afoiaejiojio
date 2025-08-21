//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void play_haunted_house()
{
    system("clear");
    printf("You wake up in a cold, isolated Victorian mansion. A cold wind whips through the crumbling walls, and the only sound is your breathing and the clock ticking. You have no memory of how you ended up in this place, only a sense of dread and impending doom.\n");

    // Randomly generate a path through the house
    int path = rand() % 3;

    // Create a haunted object to interact with
    struct haunted_object
    {
        char name[20];
        int room_num;
        int is_active;
    } haunted_objects[] = {
        {"Mr. Bartholomew", 1, 1},
        {"The Blood Countess", 3, 1},
        {"The Disembodied Hand", 2, 1}
    };

    // Move through the house, encountering haunted objects
    switch (path)
    {
        case 0:
            printf("You wander through a dimly lit hallway, the smell of decaying flowers and blood filling your nostrils. You hear a rustling in the shadows, but when you turn to face your fears, nothing is there.\n");
            break;
        case 1:
            printf("You hear a soft whisper in your ear, 'Follow me...'. You feel a cold hand brush against your skin, and you swear you see a ghostly figure standing in the doorway.\n");
            break;
        case 2:
            printf("You find a bloodstained letter, detailing a gruesome ritual and the summoning of a demon. You feel a presence in the room, and your heart skips a beat.\n");
            break;
    }

    // Interact with the haunted object
    if (haunted_objects[path].is_active)
    {
        printf("What do you do? (Press 1 to fight, 2 to flee, 3 to appease)\n");
        int choice = rand() % 3;

        switch (choice)
        {
            case 0:
                printf("You attempt to fight back, but the haunted object is too powerful and you are overcome.\n");
                break;
            case 1:
                printf("You flee from the haunted object, running through the halls of the house.\n");
                break;
            case 2:
                printf("You attempt to appease the haunted object, but it is too late. It feeds on your fear and you are consumed.\n");
                break;
        }
    }

    // End the game
    printf("The mansion crumbles around you as you die. The end.\n");
}

int main()
{
    play_haunted_house();

    return 0;
}