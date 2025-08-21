//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISTANCE 1000000000.0
#define MIN_DISTANCE 6371000.0
#define EARTH_RADIUS 6371000.0
#define NUM_SAMPLES 1000000

double getDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1) * cos(lat2) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    double distance = EARTH_RADIUS * c;
    return distance;
}

int main() {
    srand(time(0));

    double earthRadius = EARTH_RADIUS;
    double minDistance = MIN_DISTANCE;
    double maxDistance = MAX_DISTANCE;

    int numAliens = 0;
    int numInvasions = 0;

    for (int i = 0; i < NUM_SAMPLES; i++) {
        double lat1 = (double)rand() / RAND_MAX * 180 - 90;
        double lon1 = (double)rand() / RAND_MAX * 360 - 180;
        double lat2 = (double)rand() / RAND_MAX * 180 - 90;
        double lon2 = (double)rand() / RAND_MAX * 360 - 180;

        double distance = getDistance(lat1, lon1, lat2, lon2);

        if (distance >= minDistance && distance <= maxDistance) {
            numAliens++;
        }

        if (distance <= 1000) {
            numInvasions++;
        }
    }

    double invasionProbability = ((double)numInvasions / NUM_SAMPLES) * 100;

    printf("There are %d aliens within %lf meters of Earth.\n", numAliens, minDistance);
    printf("There is a %.2f%% chance of an alien invasion.\n", invasionProbability);

    return 0;
}