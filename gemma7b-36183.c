//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void haunted_house(int);

int main()
{
    int i;

    for(i = 0; i < 10; i++)
    {
        haunted_house(i);
    }

    return 0;
}

void haunted_house(int floor)
{
    int r, g, b;
    char sound[100];

    srand(time(NULL));

    r = rand() % 255;
    g = rand() % 255;
    b = rand() % 255;

    sprintf(sound, "Sound: Scream %d", floor);

    printf("\nFloor %d:", floor);
    printf("\nColor: RGB (%d, %d, %d)\n", r, g, b);
    printf("%s\n", sound);

    switch(floor)
    {
        case 1:
            printf("The door creaks open.\n");
            break;
        case 2:
            printf("A cold wind whispers secrets.\n");
            break;
        case 3:
            printf("A ghostly figure roams the halls.\n");
            break;
        case 4:
            printf("The scent of burning incense fills the air.\n");
            break;
        case 5:
            printf("The sound of a clock ticking echoes through the house.\n");
            break;
        case 6:
            printf("A disembodied hand reaches out from the shadows.\n");
            break;
        case 7:
            printf("The hairs on your neck stand on end.\n");
            break;
        case 8:
            printf("A cold wind blows through the corridors.\n");
            break;
        case 9:
            printf("The sound of a violin playing a mournful melody.\n");
            break;
        case 10:
            printf("You hear your own voice echoing in the hallway.\n");
            break;
    }
}