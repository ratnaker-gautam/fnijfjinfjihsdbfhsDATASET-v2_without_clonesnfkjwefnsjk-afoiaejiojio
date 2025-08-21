//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void main()
{
    time_t t = time(NULL);
    srand(t);

    int haunted_house_num = rand() % 3;

    switch (haunted_house_num)
    {
        case 0:
            printf("You have entered the Haunted Manor of Mortimer Croak.\n");
            break;
        case 1:
            printf("You have entered the Bloodstained Castle of Bartholomew Bloodsworth.\n");
            break;
        case 2:
            printf("You have entered the Spooky Shack of Sally Sue.\n");
            break;
    }

    printf("The front door creaks open, and a cold wind blows through the halls.\n");
    printf("Suddenly, you hear a shuffling sound in the attic.\n");
    printf("You feel a presence watching you, and your hairs stand on end.\n");

    int sound_num = rand() % 3;

    switch (sound_num)
    {
        case 0:
            printf("You hear a disembodied scream.\n");
            break;
        case 1:
            printf("You hear a dragging sound.\n");
            break;
        case 2:
            printf("You hear a ghostly moan.\n");
            break;
    }

    printf("You turn around, but there is nothing there.\n");
    printf("You feel a sense of dread, and your heart skips a beat.\n");

    sleep(rand() % 5);

    printf("The sound of your own breathing fills your ears.\n");
    printf("Suddenly, you hear a soft whisper in your ear.\n");
    printf("The voice is cold and sinister, and it whispers your name.\n");

    sleep(rand() % 5);

    printf("You wake up, drenched in sweat, and your heart is pounding.\n");
    printf("You have escaped the Haunted House, but the memory of your experience will linger forever.\n");

    return 0;
}