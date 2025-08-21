//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define EARTH_CIRCUMFERENCE 40075.04
#define EARTH_RADIUS 6371.222
#define FREQUENCY_OF_ALIEN_WAVE 7.2E12
#define ALIEN_SIGNAL_AMPLITUDE 1.2E-22

typedef struct {
    double longitude, latitude;
} location_t;

location_t earth_location = {-73.942778, 40.748441};

int main() {
    srand(time(NULL));
    int alien_count = 0;
    double signal_strength, distance;

    printf("\n\t********************************************************\n");
    printf("\t*                                                      *\n");
    printf("\t*                  Alien Invasion Probability         *\n");
    printf("\t*                      Calculator                    *\n");
    printf("\t*                                                      *\n");
    printf("\t*                                                      *\n");
    printf("\t*                                                      *\n");
    printf("\t********************************************************\n\n");

    while (1) {
        signal_strength = rand() % 10000 / 100.0;
        distance = pow(pow(EARTH_RADIUS, 2) + pow(FREQUENCY_OF_ALIEN_WAVE * 2 * M_PI * earth_location.latitude / 180 * M_PI / 180, 2) - pow(EARTH_RADIUS * 2, 2), 0.5);
        distance += pow(pow(EARTH_RADIUS, 2) + pow(FREQUENCY_OF_ALIEN_WAVE * 2 * M_PI * earth_location.longitude / 180 * M_PI / 180, 2) - pow(EARTH_RADIUS * 2, 2), 0.5);
        distance = sqrt(distance);

        printf("\n\tSignal Strength: %.2f %%\n", signal_strength * 100);
        printf("\tDistance to Aliens: %.2f km\n", distance * 1000);

        if (signal_strength > 1.0 && distance <= EARTH_CIRCUMFERENCE / (2 * M_PI * EARTH_RADIUS)) {
            alien_count++;
            printf("\tAlien invasion detected! Aliens found %.0f km away.\n", distance * 1000);
            printf("\tNumber of alien ships: %d\n", alien_count);
            break;
        }
    }

    printf("\n\tPress Enter to continue...");
    getchar();
    return 0;
}