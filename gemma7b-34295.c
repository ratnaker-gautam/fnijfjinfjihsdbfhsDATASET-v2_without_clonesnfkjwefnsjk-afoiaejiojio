//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISTANCE 1000

int main()
{
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random destination point
    int x_dest = rand() % MAX_DISTANCE;
    int y_dest = rand() % MAX_DISTANCE;

    // Initialize the current position
    int x_curr = 0;
    int y_curr = 0;

    // Set the target course
    int course = rand() % 360;

    // Simulate navigation
    while (x_curr != x_dest || y_curr != y_dest)
    {
        // Calculate the distance to the destination
        int distance = sqrt(x_dest - x_curr) + sqrt(y_dest - y_curr);

        // Adjust the course if necessary
        if (distance > MAX_DISTANCE / 2)
        {
            course = (course + 90) % 360;
        }

        // Update the current position
        x_curr += distance * cos(course * 3.14159 / 180);
        y_curr += distance * sin(course * 3.14159 / 180);

        // Print the current position
        printf("Current position: (%d, %d)\n", x_curr, y_curr);

        // Sleep for a while
        sleep(1);
    }

    // Print the destination position
    printf("Destination position: (%d, %d)\n", x_dest, y_dest);

    return 0;
}