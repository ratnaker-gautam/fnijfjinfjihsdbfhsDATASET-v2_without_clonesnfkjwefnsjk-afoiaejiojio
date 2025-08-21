//Gemma-7B DATASET v1.0 Category: Elevator Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_FLOORS 10
#define MAX_PIGS 5

typedef struct Pig
{
    int floor;
    char name[20];
} Pig;

Pig pigs[MAX_PIGS];

void simulate_elevator(int current_floor, int target_floor)
{
    // Calculate the direction of travel
    int direction = target_floor - current_floor;

    // Move the elevator
    for (int i = 0; i < abs(direction); i++)
    {
        current_floor += direction;

        // Simulate the elevator stopping on each floor
        printf("The elevator is on floor %d.\n", current_floor);

        // Sleep for a random amount of time
        sleep(rand() % 5);
    }

    // Reach the target floor
    printf("The elevator has reached floor %d.\n", target_floor);
}

int main()
{
    // Initialize the pigs
    for (int i = 0; i < MAX_PIGS; i++)
    {
        pigs[i].floor = rand() % MAX_FLOORS;
        pigs[i].name[0] = 'A' + i;
    }

    // Simulate the elevator
    simulate_elevator(0, pigs[0].floor);

    return 0;
}