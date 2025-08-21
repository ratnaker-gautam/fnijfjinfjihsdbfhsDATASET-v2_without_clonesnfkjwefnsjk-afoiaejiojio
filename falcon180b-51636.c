//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_YEARS 100
#define MIN_DISTANCE 1
#define MAX_DISTANCE 100
#define EARTH_RADIUS 6371 // in km
#define LIGHT_SPEED 299792 // in km/s

struct Alien {
    double distance;
    double speed;
    double arrival_year;
};

double rand_double(double min, double max) {
    return (double)rand() / RAND_MAX * (max - min) + min;
}

int main() {
    srand(time(NULL));

    int num_aliens = rand() % MAX_ALIENS + 1;
    struct Alien aliens[num_aliens];

    printf("Number of aliens invading Earth: %d\n", num_aliens);

    for (int i = 0; i < num_aliens; i++) {
        aliens[i].distance = rand_double(MIN_DISTANCE, MAX_DISTANCE) * LIGHT_SPEED;
        aliens[i].speed = rand_double(LIGHT_SPEED / 2, LIGHT_SPEED);
        aliens[i].arrival_year = (aliens[i].distance / aliens[i].speed) + 2022;
    }

    printf("Aliens' distances from Earth:\n");
    for (int i = 0; i < num_aliens; i++) {
        printf("Alien %d: %.2f light years away\n", i + 1, aliens[i].distance / LIGHT_SPEED);
    }

    printf("\n");
    for (int year = 2022; year <= 2122; year++) {
        int num_arrivals = 0;
        for (int i = 0; i < num_aliens; i++) {
            if (aliens[i].arrival_year == year) {
                num_arrivals++;
            }
        }
        printf("Invasion probability for year %d: %.2f%% (%d aliens)\n", year, 100 * num_arrivals / num_aliens, num_arrivals);
    }

    return 0;
}