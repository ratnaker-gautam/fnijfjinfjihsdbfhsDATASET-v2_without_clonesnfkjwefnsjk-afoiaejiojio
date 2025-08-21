//MISTRAL-7B DATASET v1.0 Category: GPS Navigation Simulation ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_COORDINATES 100
#define SPEED 60
#define DELAY_MS 50

typedef struct {
    double latitude;
    double longitude;
    double heading;
} GPS_Data;

GPS_Data current_position = {0.0, 0.0, 0.0};
GPS_Data next_position;
double distance;

void generateRandomPosition() {
    current_position.latitude = rand() / (double)RAND_MAX * 180.0 - 90.0;
    current_position.longitude = rand() / (double)RAND_MAX * 360.0;
}

void updatePosition() {
    next_position.latitude = current_position.latitude + sin(current_position.heading * M_PI / 180.0) * SPEED / 111325.0;
    next_position.longitude = current_position.longitude + cos(current_position.heading * M_PI / 180.0) * SPEED / 111325.0 * cos(M_PI * current_position.latitude / 180.0);

    distance = sqrt(pow(next_position.latitude - current_position.latitude, 2) + pow(next_position.longitude - current_position.longitude, 2));
}

int main() {
    srand(time(NULL));

    printf("Simulating GPS Navigation...\n");

    while (1) {
        generateRandomPosition();
        printf("Current position: (%lf, %lf)\n", current_position.latitude, current_position.longitude);

        updatePosition();

        printf("Next position: (%lf, %lf)\n", next_position.latitude, next_position.longitude);
        printf("Distance to next position: %lf km\n", distance / 1000.0);

        if (distance < 0.1) {
            printf("Reached the next destination.\n");
            current_position = next_position;
            generateRandomPosition();
        }

        usleep(DELAY_MS * 1000);
    }

    return 0;
}