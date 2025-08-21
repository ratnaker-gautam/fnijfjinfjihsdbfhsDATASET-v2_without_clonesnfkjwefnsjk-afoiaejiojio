//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TRIES 1000
#define MAX_ALIENS 100
#define MAX_DISTANCE 10000
#define EARTH_RADIUS 6371

struct alien {
    double x;
    double y;
    double z;
    double distance;
};

double rand_double(double min, double max) {
    return ((double) rand() / RAND_MAX) * (max - min) + min;
}

void generate_aliens(struct alien aliens[], int num_aliens) {
    srand(time(NULL));
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].x = rand_double(-MAX_DISTANCE, MAX_DISTANCE);
        aliens[i].y = rand_double(-MAX_DISTANCE, MAX_DISTANCE);
        aliens[i].z = rand_double(0, MAX_DISTANCE);
        aliens[i].distance = sqrt(pow(aliens[i].x, 2) + pow(aliens[i].y, 2) + pow(aliens[i].z, 2));
    }
}

int main() {
    int num_aliens;
    printf("How many aliens do you want to simulate? ");
    scanf("%d", &num_aliens);

    struct alien aliens[MAX_ALIENS];
    generate_aliens(aliens, num_aliens);

    int num_tries = 0;
    while (num_tries < MAX_TRIES) {
        double earth_x = rand_double(-EARTH_RADIUS, EARTH_RADIUS);
        double earth_y = rand_double(-EARTH_RADIUS, EARTH_RADIUS);
        double earth_z = 0;

        double min_distance = MAX_DISTANCE;
        for (int i = 0; i < num_aliens; i++) {
            double dx = aliens[i].x - earth_x;
            double dy = aliens[i].y - earth_y;
            double dz = aliens[i].z - earth_z;

            double distance = sqrt(pow(dx, 2) + pow(dy, 2) + pow(dz, 2));

            if (distance < min_distance) {
                min_distance = distance;
            }
        }

        if (min_distance <= EARTH_RADIUS) {
            printf("Invasion successful after %d tries!\n", num_tries + 1);
            break;
        }

        num_tries++;
    }

    return 0;
}