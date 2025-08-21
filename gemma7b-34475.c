//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void spooky_sounds(void)
{
    int rand_num = rand() % 3;
    switch (rand_num)
    {
        case 0:
            printf("Screaming...\n");
            break;
        case 1:
            printf("Footsteps...\n");
            break;
        case 2:
            printf("Whispering...\n");
            break;
    }
}

void creepy_haunt(void)
{
    printf("You hear a faint scratching sound coming from the corridor...\n");
    spooky_sounds();
    printf("A cold wind blows through the halls, extinguishing the candles...\n");
    spooky_sounds();
    printf("The hairs on your neck stand on end as you feel an icy hand brush against your skin...\n");
    spooky_sounds();
    printf("Suddenly, the door to the room swings open, and a ghostly figure steps into the light...\n");
    printf("The figure is tall and gaunt, with long, flowing hair and piercing eyes...\n");
    printf("The figure speaks in a disembodied voice...\n");
    printf("‘You are not welcome here,’ the figure whispers...\n");
    printf("Do you flee or confront the figure?\n");
    int choice = getchar();

    switch (choice)
    {
        case 'f':
            printf("You flee, and the ghostly figure fades into the shadows...\n");
            break;
        case 'c':
            printf("You confront the figure, and a battle ensues...\n");
            break;
    }
}

int main()
{
    srand(time(NULL));
    creepy_haunt();
    return 0;
}