//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIES 100
#define MAX_DISTANCE 100000
#define MIN_DISTANCE 1000
#define EARTH_RADIUS 6371
#define NUM_CITIES 1000
#define CITY_SIZE 10

struct city {
    double lat;
    double lon;
};

void generate_cities(struct city cities[NUM_CITIES]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_CITIES; i++) {
        cities[i].lat = (double)rand() / RAND_MAX * 90 - 45;
        cities[i].lon = (double)rand() / RAND_MAX * 180 - 90;
    }
}

double distance(double lat1, double lon1, double lat2, double lon2) {
    double dlat = lat2 - lat1;
    double dlon = lon2 - lon1;
    double a = sin(dlat / 2) * sin(dlat / 2) + cos(lat1) * cos(lat2) * sin(dlon / 2) * sin(dlon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return EARTH_RADIUS * c;
}

int main() {
    struct city cities[NUM_CITIES];
    generate_cities(cities);

    int num_tries = 0;
    int num_hits = 0;

    while (num_tries < MAX_TRIES) {
        double alien_lat = (double)rand() / RAND_MAX * 90 - 45;
        double alien_lon = (double)rand() / RAND_MAX * 180 - 90;

        int num_cities_in_range = 0;
        for (int i = 0; i < NUM_CITIES; i++) {
            double dist = distance(alien_lat, alien_lon, cities[i].lat, cities[i].lon);
            if (dist >= MIN_DISTANCE && dist <= MAX_DISTANCE) {
                num_cities_in_range++;
            }
        }

        if (num_cities_in_range > 0) {
            num_hits++;
        }

        num_tries++;
    }

    double invasion_probability = ((double)num_hits / num_tries) * 100;
    printf("The probability of an alien invasion is %.2f%%\n", invasion_probability);

    return 0;
}