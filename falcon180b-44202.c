//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIALS 1000
#define MAX_ALIENS 100
#define MAX_CITIES 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point center;
    int radius;
} Circle;

typedef struct {
    int x;
    int y;
    int population;
} City;

void generate_cities(City cities[], int num_cities) {
    srand(time(NULL));
    for (int i = 0; i < num_cities; i++) {
        cities[i].x = rand() % MAX_CITIES;
        cities[i].y = rand() % MAX_CITIES;
        cities[i].population = rand() % MAX_CITIES;
    }
}

int distance(int x1, int y1, int x2, int y2) {
    int dx = x2 - x1;
    int dy = y2 - y1;
    return dx * dx + dy * dy;
}

void generate_aliens(Circle aliens[], int num_aliens) {
    srand(time(NULL));
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].center.x = rand() % MAX_ALIENS;
        aliens[i].center.y = rand() % MAX_ALIENS;
        aliens[i].radius = rand() % MAX_ALIENS;
    }
}

int main() {
    City cities[MAX_CITIES];
    Circle aliens[MAX_ALIENS];

    int num_cities = rand() % MAX_CITIES + 1;
    int num_aliens = rand() % MAX_ALIENS + 1;

    generate_cities(cities, num_cities);
    generate_aliens(aliens, num_aliens);

    int num_trials = 0;
    int num_invasions = 0;

    while (num_trials < MAX_TRIALS) {
        int invasion = 0;

        for (int i = 0; i < num_aliens; i++) {
            for (int j = 0; j < num_cities; j++) {
                if (distance(aliens[i].center.x, aliens[i].center.y, cities[j].x, cities[j].y) <= aliens[i].radius) {
                    invasion = 1;
                    break;
                }
            }

            if (invasion) {
                break;
            }
        }

        if (invasion) {
            num_invasions++;
        }

        num_trials++;
    }

    double probability = ((double) num_invasions / num_trials) * 100;

    printf("Probability of alien invasion: %.2f%%\n", probability);

    return 0;
}