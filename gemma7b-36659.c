//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

int main()
{
    system("clear");
    printf("You have entered the Haunted House of Doom...\n");

    // Randomly choose a spooky sound
    int sound = rand() % 3;
    switch (sound)
    {
        case 0:
            printf("CREAKING DOORS...\n");
            break;
        case 1:
            printf("SCREAMING GHOST...\n");
            break;
        case 2:
            printf("Hissing Snake...\n");
            break;
    }

    // Create a creepy atmosphere
    int i = 0;
    for (i = 0; i < 10; i++)
    {
        printf(".");
    }
    printf("\n");

    // Simulate a ghostly encounter
    int encounter = rand() % 2;
    switch (encounter)
    {
        case 0:
            printf("A disembodied hand reaches out from the darkness...\n");
            break;
        case 1:
            printf("A cold wind blows through the halls, carrying with it the scent of decay...\n");
            break;
    }

    // Make the user feel helpless
    printf("You are trapped in the Haunted House of Doom. There is no escape...\n");

    // Wait for the user to exit
    system("pause");

    return 0;
}