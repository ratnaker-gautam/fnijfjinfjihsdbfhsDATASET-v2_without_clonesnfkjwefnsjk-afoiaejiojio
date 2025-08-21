//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define SATELLITE_COUNT 27
#define ALIEN_SHIP_RADIUS 1500.0
#define DETECTION_RADIUS 500.0
#define PROBABILITY_THRESHOLD 0.05

typedef struct {
    double longitude;
    double latitude;
} Satellite;

double euclidean_distance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
}

int main() {
    srand(time(NULL));

    Satellite satellites[SATELLITE_COUNT];

    for (int i = 0; i < SATELLITE_COUNT; i++) {
        satellites[i].longitude = (double) rand() / RAND_MAX * 360.0;
        satellites[i].latitude = (double) rand() / RAND_MAX * 180.0;
    }

    double closest_distance = DETECTION_RADIUS;
    int invaded = 0;

    for (int i = 0; i < 10000; i++) {
        double random_x = rand() / (double) RAND_MAX * 6000.0;
        double random_y = rand() / (double) RAND_MAX * 6000.0;

        for (int j = 0; j < SATELLITE_COUNT; j++) {
            double distance = euclidean_distance(satellites[j].longitude, satellites[j].latitude, random_x, random_y);

            if (distance < closest_distance) {
                closest_distance = distance;
                continue;
            }

            if (distance < ALIEN_SHIP_RADIUS + DETECTION_RADIUS) {
                printf("Alien invasion detected at (%f, %f)!\n", satellites[j].longitude, satellites[j].latitude);
                invaded = 1;
                break;
            }
        }

        if (invaded) {
            break;
        }
    }

    if (!invaded) {
        printf("No alien invasion detected.\n");
    }

    return 0;
}