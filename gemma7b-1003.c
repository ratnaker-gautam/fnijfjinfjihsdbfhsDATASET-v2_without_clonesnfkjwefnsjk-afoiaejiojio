//Gemma-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SAMPLE_SIZE 1000
#define MAX_DIRECTIONS 4

typedef struct Point {
    double x;
    double y;
} Point;

Point generate_point() {
    Point point;
    point.x = rand() % SAMPLE_SIZE;
    point.y = rand() % SAMPLE_SIZE;
    return point;
}

int main() {
    int i;
    int direction_index = 0;
    Point current_point = generate_point();
    Point destination_point = generate_point();

    // Simulate GPS navigation by moving the current point towards the destination point
    while (current_point.x != destination_point.x || current_point.y != destination_point.y) {
        switch (direction_index) {
            case 0:
                current_point.x++;
                break;
            case 1:
                current_point.y++;
                break;
            case 2:
                current_point.x--;
                break;
            case 3:
                current_point.y--;
                break;
        }

        // Update the direction index randomly
        direction_index = rand() % MAX_DIRECTIONS;

        // Print the current point
        printf("Current point: (%f, %f)\n", current_point.x, current_point.y);

        // Sleep for a simulated GPS update
        sleep(1);
    }

    // Print the final destination point
    printf("Final destination point: (%f, %f)\n", destination_point.x, destination_point.y);

    return 0;
}