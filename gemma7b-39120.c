//Gemma-7B DATASET v1.0 Category: Fitness Tracker ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 10

int main()
{
    // Survivor name
    char name[MAX_CHAR];

    // Resource levels
    int water = 100;
    int food = 80;
    int ammo = 20;

    // Fitness tracker data
    int steps_taken = 0;
    int distance_traveled = 0;
    int calories_burned = 0;

    // Display survivor information
    printf("**Survivor Name:** %s\n", name);

    // Display resource levels
    printf("**Water:** %d%\n", water);
    printf("**Food:** %d%\n", food);
    printf("**Ammo:** %d\n", ammo);

    // Display fitness tracker data
    printf("**Steps Taken:** %d\n", steps_taken);
    printf("**Distance Traveled:** %d miles\n", distance_traveled);
    printf("**Calories Burned:** %d\n", calories_burned);

    // Calculate and display calories burned
    calories_burned = steps_taken * 2 + distance_traveled * 4;
    printf("**Total Calories Burned:** %d\n", calories_burned);

    // Update resource levels
    if (calories_burned > food)
    {
        food -= calories_burned - food;
    }
    else
    {
        water -= (calories_burned * 2) / water;
    }

    // Display updated resource levels
    printf("**Updated Resource Levels:**\n");
    printf("**Water:** %d%\n", water);
    printf("**Food:** %d%\n", food);

    return 0;
}