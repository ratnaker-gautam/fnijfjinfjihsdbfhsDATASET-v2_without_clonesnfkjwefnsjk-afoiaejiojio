//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    time_t t;
    srand(time(&t));

    int r = rand() % 4;

    switch (r)
    {
        case 0:
            printf("The front door creaks open, but no one is there.\n");
            break;
        case 1:
            printf("A cold wind blows through the halls, the smell of decay fills the air.\n");
            break;
        case 2:
            printf("A disembodied voice whispers in your ear, 'You will not escape...'\n");
            break;
        case 3:
            printf("The hairs on your neck stand on end, you feel a cold hand brush against your back.\n");
            break;
    }

    printf("The hairs on your neck stand on end, you hear a faint scratching sound.\n");
    printf("You hear footsteps coming down the hallway, but there is no one there.\n");
    printf("You feel a sudden gust of cold wind, the hairs on your neck stand on end.\n");
    printf("Suddenly, a door slams shut, and a cold wind blows through the halls.\n");
    printf("The sound of your own breathing echoes through the house.\n");

    sleep(1);

    printf("The house settles down, and the only sound is your breathing.\n");
    printf("You feel a sense of relief, but you know that the house is not empty.\n");
    printf("The hairs on your neck stand on end, and you feel a cold hand brush against your back.\n");

    sleep(1);

    printf("The hairs on your neck stand on end, and you hear a faint scratching sound.\n");
    printf("You hear footsteps coming down the hallway, but there is no one there.\n");
    printf("You feel a sudden gust of cold wind, the hairs on your neck stand on end.\n");
    printf("Suddenly, a door slams shut, and a cold wind blows through the halls.\n");
    printf("The sound of your own breathing echoes through the house.\n");

    sleep(1);

    printf("The house settles down, and the only sound is your breathing.\n");
    printf("You feel a sense of relief, but you know that the house is not empty.\n");
    printf("The hairs on your neck stand on end, and you feel a cold hand brush against your back.\n");

    sleep(1);

    printf("You wake up, drenched in sweat, and find that the hairs on your neck are still standing on end.\n");
    printf("You feel a sense of dread, and you know that the house is not safe.\n");

    return;
}