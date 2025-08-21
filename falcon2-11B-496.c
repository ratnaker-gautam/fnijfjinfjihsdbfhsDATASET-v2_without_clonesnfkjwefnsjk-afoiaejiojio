//Falcon2-11B DATASET v1.0 Category: Fitness Tracker ; Style: recursive
#include <stdio.h>

void fitness_tracker(int steps, int distance, int calories);

void display(int steps, int distance, int calories);

int calculate(int steps, int distance);

int main()
{
    int steps = 1000;
    int distance = 5;
    int calories = 0;

    fitness_tracker(steps, distance, calories);

    return 0;
}

void fitness_tracker(int steps, int distance, int calories)
{
    if (steps > 0)
    {
        int temp_calories = calculate(steps, distance);

        if (temp_calories > 0)
        {
            calories += temp_calories;

            display(steps, distance, calories);

            fitness_tracker(steps - 1, distance, calories);
        }
        else
        {
            printf("No calories burned.\n");
        }
    }
    else
    {
        display(steps, distance, calories);
    }
}

void display(int steps, int distance, int calories)
{
    printf("Steps: %d\n", steps);
    printf("Distance: %d\n", distance);
    printf("Calories burned: %d\n", calories);
}

int calculate(int steps, int distance)
{
    return (steps * distance) / 10;
}