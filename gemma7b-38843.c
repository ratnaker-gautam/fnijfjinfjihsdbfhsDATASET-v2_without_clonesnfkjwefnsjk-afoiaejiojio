//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    int i, j, k, l;
    char c, d;
    float x, y, z;

    time_t t = time(NULL);
    srand(t);

    x = (float)rand() / (float)RAND_MAX;
    y = (float)rand() / (float)RAND_MAX;
    z = (float)rand() / (float)RAND_MAX;

    printf("The weather is...");

    if (x < 0.2)
    {
        printf("COLD as a polar bear's toe!\n");
    }
    else if (x >= 0.2 && x < 0.5)
    {
        printf("PERFECT for a picnic in the park!\n");
    }
    else if (x >= 0.5 && x < 0.7)
    {
        printf("HOT as a pizza in the oven!\n");
    }
    else if (x >= 0.7 && x < 0.9)
    {
        printf("PERFECT for a swim in the ocean!\n");
    }
    else
    {
        printf("RAINING cats and dogs!\n");
    }

    printf("And the wind blows...");

    switch (rand() % 4)
    {
        case 0:
            printf("Gentle as a baby's breath.\n");
            break;
        case 1:
            printf("Strong as a hurricane.\n");
            break;
        case 2:
            printf("Crazy as a drunken sailor.\n");
            break;
        case 3:
            printf("Wild as a lion's roar.\n");
            break;
    }

    printf("Have a nice day!\n");

    return 0;
}