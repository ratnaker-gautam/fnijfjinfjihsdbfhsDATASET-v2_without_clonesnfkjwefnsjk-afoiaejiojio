//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: happy
#include <stdio.h>
#include <stdlib.h>

void main()
{
    system("clear");
    printf("Welcome to The Haunted Mansion of Morbius Manor!\n");
    printf("Prepare for a spine-tingling journey into the abyss...\n");

    // Create a ghostly character
    int ghostly_character = rand() % 2;
    switch (ghostly_character)
    {
        case 0:
            printf("A disembodied hand reaches out from the shadows...\n");
            break;
        case 1:
            printf("A ghostly figure whispers secrets in your ear...\n");
            break;
    }

    // Set the mood with flickering lights
    int light_flicker = rand() % 2;
    switch (light_flicker)
    {
        case 0:
            printf("The candles flicker and dance...\n");
            break;
        case 1:
            printf("The lights flicker and dim... \n");
            break;
    }

    // Play creepy music
    system("play creepy_music.mp3");

    // Create an eerie atmosphere
    printf("You hear footsteps in the hallway...\n");
    printf("The wind howls through the trees...\n");
    printf("You feel a cold wind blowing on your skin...\n");

    // Ask the user to leave
    printf("Please leave the haunted mansion...\n");

    // Pause for effect
    system("pause");

    // Return to the main menu
    main();
}