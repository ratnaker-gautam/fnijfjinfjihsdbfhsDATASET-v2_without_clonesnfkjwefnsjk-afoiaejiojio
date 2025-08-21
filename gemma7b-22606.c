//Gemma-7B DATASET v1.0 Category: Robot movement control ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

void dance(void)
{
    // Randomly choose a direction
    int direction = rand() % 4;

    // Move forward, backward, left, or right
    switch (direction)
    {
        case 0:
            printf("C robot is moving forward.\n");
            break;
        case 1:
            printf("C robot is moving backward.\n");
            break;
        case 2:
            printf("C robot is moving left.\n");
            break;
        case 3:
            printf("C robot is moving right.\n");
            break;
    }

    // Perform a random dance move
    switch (rand() % 3)
    {
        case 0:
            printf("C robot is doing a backflip.\n");
            break;
        case 1:
            printf("C robot is doing a cartwheel.\n");
            break;
        case 2:
            printf("C robot is doing a shuffle.\n");
            break;
    }

    // Pause for a while
    sleep(rand() % 5);
}

int main(void)
{
    // Dance for a while
    for (int i = 0; i < 10; i++)
    {
        dance();
    }

    return 0;
}