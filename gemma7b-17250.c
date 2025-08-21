//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    system("CLS");
    srand(time(NULL));

    // Create a haunted house environment
    char house[100] = "....................................................................\r\n"
                              "                                 |\r\n"
                              "                                 |\r\n"
                              "                                 |\r\n"
                              "                                 |\r\n"
                              "...................................................................\r\n";

    // Add spooky sounds and music
    system("start C:\\Windows\\Media\\Sounds\\Creepy_music.wav");

    // Open the front door
    printf("You hear a creak on the front door...\r\n");
    printf("You cautiously open the door...\r\n");

    // Randomly generate a spooky encounter
    int encounter = rand() % 3;

    // Ghostly encounter
    if (encounter == 0)
    {
        printf("A cold wind blows through the halls...\r\n");
        printf("You see a ghostly figure hovering in the corner...\r\n");
        printf("The figure turns its head and stares at you...\r\n");
        printf("You feel a sense of dread and terror...\r\n");
    }

    // Demon encounter
    else if (encounter == 1)
    {
        printf("A burning smell fills the air...\r\n");
        printf("You hear footsteps running up the stairs...\r\n");
        printf("You see a demon standing in the hallway...\r\n");
        printf("The demon's eyes meet yours...\r\n");
        printf("You feel a wave of fear and terror...\r\n");
    }

    // Witch encounter
    else if (encounter == 2)
    {
        printf("You hear a hissing sound...\r\n");
        printf("You see a witch standing in the living room...\r\n");
        printf("The witch's eyes are burning red...\r\n");
        printf("You feel a sense of dread and terror...\r\n");
    }

    // Close the front door
    printf("You slam the door shut...\r\n");

    // Wait for a while
    sleep(5);

    // End the music
    system("pause");
}