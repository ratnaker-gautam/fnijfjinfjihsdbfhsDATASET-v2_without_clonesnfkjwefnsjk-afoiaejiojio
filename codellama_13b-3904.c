//Code Llama-13B DATASET v1.0 Category: GPS Navigation Simulation ; Style: Sherlock Holmes
// GPS Navigation Simulation in a Sherlock Holmes style

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISTANCE 1000
#define MAX_SPEED 100

// Function to generate random coordinates
void generate_coordinates(int *x, int *y) {
    *x = rand() % MAX_DISTANCE;
    *y = rand() % MAX_DISTANCE;
}

// Function to calculate the distance between two points
int calculate_distance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

int main() {
    int x1, y1, x2, y2, distance;

    srand(time(NULL));

    // Generate initial coordinates
    generate_coordinates(&x1, &y1);

    // Generate destination coordinates
    generate_coordinates(&x2, &y2);

    // Calculate the distance between the two points
    distance = calculate_distance(x1, y1, x2, y2);

    // Print the coordinates and distance
    printf("Initial coordinates: (%d, %d)\n", x1, y1);
    printf("Destination coordinates: (%d, %d)\n", x2, y2);
    printf("Distance: %d\n", distance);

    // Simulate navigation
    while (distance > 0) {
        // Generate random coordinates
        generate_coordinates(&x1, &y1);

        // Calculate the new distance
        distance = calculate_distance(x1, y1, x2, y2);

        // Print the new coordinates and distance
        printf("Current coordinates: (%d, %d)\n", x1, y1);
        printf("Distance: %d\n", distance);

        // Sleep for 1 second
        sleep(1);
    }

    printf("Destination reached!\n");

    return 0;
}