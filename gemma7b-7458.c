//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DIRECTIONS 4

typedef struct Direction {
    char name[20];
    int x_offset;
    int y_offset;
    float bearing;
} Direction;

Direction directions[MAX_DIRECTIONS] = {
    {"North", 0, 1, 0.0f},
    {"East", 1, 0, 90.0f},
    {"South", 0, -1, 180.0f},
    {"West", -1, 0, 270.0f}
};

int main() {
    int current_direction_index = 0;
    char current_direction_name[20];
    int x_position = 0;
    int y_position = 0;
    float bearing = 0.0f;

    srand(time(NULL));

    // Simulate navigation for 10 iterations
    for (int i = 0; i < 10; i++) {
        // Calculate the new direction
        current_direction_index = rand() % MAX_DIRECTIONS;
        strcpy(current_direction_name, directions[current_direction_index].name);

        // Update the position and bearing
        x_position += directions[current_direction_index].x_offset;
        y_position += directions[current_direction_index].y_offset;
        bearing = directions[current_direction_index].bearing;

        // Print the current position and direction
        printf("Current position: (x, y) = (%d, %d)\n", x_position, y_position);
        printf("Current direction: %s\n", current_direction_name);
        printf("Bearing: %.2f degrees\n", bearing);

        // Sleep for a random amount of time
        sleep(rand() % 5);
    }

    return 0;
}