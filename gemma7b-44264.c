//Gemma-7B DATASET v1.0 Category: Traffic Flow Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define NORTH 0
#define SOUTH 1
#define EAST 2
#define WEST 3

int main()
{
    int direction = NORTH;
    int current_location = 1;
    int next_location = 2;

    char traffic_light_status = 'Y';

    while (1)
    {
        // Simulate traffic light changing
        if (traffic_light_status == 'Y')
        {
            traffic_light_status = 'G';
        }
        else if (traffic_light_status == 'G')
        {
            traffic_light_status = 'Y';
        }

        // Move traffic light to next location
        switch (direction)
        {
            case NORTH:
                next_location = (current_location + 1) % 4;
                break;
            case SOUTH:
                next_location = (current_location - 1) % 4;
                break;
            case EAST:
                next_location = (current_location + 1) % 4;
                break;
            case WEST:
                next_location = (current_location - 1) % 4;
                break;
        }

        // Update current location
        current_location = next_location;

        // Print current location
        printf("Current location: %d\n", current_location);

        // Pause
        sleep(1);
    }

    return 0;
}