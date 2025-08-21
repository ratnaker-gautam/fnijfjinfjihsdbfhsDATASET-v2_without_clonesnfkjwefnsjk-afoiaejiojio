//Gemma-7B DATASET v1.0 Category: Time Travel Simulator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
    time_t t = time(NULL);
    srand(t);

    int shape_num = rand() % 5;
    switch (shape_num)
    {
        case 0:
            printf("You are a sphere.\n");
            break;
        case 1:
            printf("You are a cube.\n");
            break;
        case 2:
            printf("You are a rectangle.\n");
            break;
        case 3:
            printf("You are a triangle.\n");
            break;
        case 4:
            printf("You are a pentagon.\n");
            break;
    }

    int color_num = rand() % 3;
    switch (color_num)
    {
        case 0:
            printf("You are red.\n");
            break;
        case 1:
            printf("You are green.\n");
            break;
        case 2:
            printf("You are blue.\n");
            break;
    }

    int size_num = rand() % 10;
    printf("Your size is %d.\n", size_num);

    printf("You are in the year %d.\n", t);

    return 0;
}