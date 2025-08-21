//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    system("CLS");
    srand(time(NULL));

    // Create a haunted house
    struct House
    {
        int rooms;
        int spirits;
        char name[20];
    } house;

    house.rooms = 5;
    house.spirits = 3;
    strcpy(house.name, "The Blackwood Manor");

    // Enter the haunted house
    printf("Welcome to %s, where the dead dance with the living.\n", house.name);
    printf("Prepare for a terrifying journey through %d haunted rooms...\n", house.rooms);

    // Randomly select a room
    int room_num = rand() % house.rooms + 1;

    // Create a ghostly encounter
    struct Spirit
    {
        char name[20];
        int haunt_level;
        int damage_level;
    } spirit;

    spirit.name[0] = 'M';
    spirit.haunt_level = 5;
    spirit.damage_level = 3;

    // Interact with the spirit
    printf("You have entered room %d. The air is thick with the scent of decay and despair.\n", room_num);
    printf("Suddenly, a cold wind blows through the halls, and you hear whispers in your ear...\n");
    printf("A ghostly figure appears, its eyes burning with an unnatural glow. Prepare for a battle of wits and will...\n");

    // Randomly determine the spirit's action
    int action = rand() % 3;

    // Attack, flee, or pacify the spirit
    switch (action)
    {
        case 0:
            printf("The spirit lashes out, its ghostly hand striking you. Prepare for a painful demise...\n");
            break;
        case 1:
            printf("The spirit flees, leaving you unharmed but shaken to the core. You escape the haunted house, forever scarred by your encounter...\n");
            break;
        case 2:
            printf("You manage to pacify the spirit, but it warns you of the dangers that lurk within the haunted house...\n");
            break;
    }

    // Exit the haunted house
    printf("You have escaped the clutches of the Blackwood Manor, but the memories of your terrifying journey remain...\n");

    return 0;
}