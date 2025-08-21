//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LATITUDE_MIN -90
#define LATITUDE_MAX 90
#define LONGITUDE_MIN -180
#define LONGITUDE_MAX 180

// Define the size of the map
#define MAP_ROWS 20
#define MAP_COLS 30

// Define the step size for each coordinate
#define LATITUDE_STEP (LATITUDE_MAX - LATITUDE_MIN) / (MAP_ROWS - 1)
#define LONGITUDE_STEP (LONGITUDE_MAX - LONGITUDE_MIN) / (MAP_COLS - 1)

void generate_map() {
    int i, j;
    for (i = 0; i < MAP_ROWS; i++) {
        for (j = 0; j < MAP_COLS; j++) {
            printf(" ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    // Generate a random map
    int map[MAP_ROWS][MAP_COLS];
    for (int i = 0; i < MAP_ROWS; i++) {
        for (int j = 0; j < MAP_COLS; j++) {
            map[i][j] = rand() % 3;
        }
    }

    // Print the map
    generate_map();
    for (int i = 0; i < MAP_ROWS; i++) {
        for (int j = 0; j < MAP_COLS; j++) {
            printf("%d ", map[i][j]);
        }
        printf("\n");
    }

    // Start the GPS simulation
    int latitude = LATITUDE_MIN + rand() % (LATITUDE_MAX - LATITUDE_MIN);
    int longitude = LONGITUDE_MIN + rand() % (LONGITUDE_MAX - LONGITUDE_MIN);
    int step_latitude = rand() % 3 - 1;
    int step_longitude = rand() % 3 - 1;

    printf("Starting GPS simulation...\n");
    while (1) {
        system("clear");
        generate_map();

        // Print the current location
        int row = (latitude - LATITUDE_MIN) / LATITUDE_STEP;
        int col = (longitude - LONGITUDE_MIN) / LONGITUDE_STEP;
        printf("Current location: (%d, %d)\n", row, col);

        // Print the path taken
        for (int i = 0; i < 10; i++) {
            if (i == 0) {
                printf("Path taken: (%d, %d) -> ", row, col);
            } else {
                printf(" -> (%d, %d)", row, col);
            }
            row += step_latitude;
            col += step_longitude;
        }
        printf("\n");

        // Move to the next location
        latitude += step_latitude;
        longitude += step_longitude;

        // Check if the simulation is over
        if (latitude < LATITUDE_MIN || latitude > LATITUDE_MAX || longitude < LONGITUDE_MIN || longitude > LONGITUDE_MAX) {
            printf("GPS simulation ended.\n");
            break;
        }

        // Wait for a random amount of time
        int wait_time = rand() % 5;
        printf("Waiting for %d seconds...\n", wait_time);
        sleep(wait_time);
    }

    return 0;
}