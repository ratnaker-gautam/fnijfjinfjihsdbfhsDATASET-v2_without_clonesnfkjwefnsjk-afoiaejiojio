//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISTANCES 1000
#define MAX_CITIES 100
#define MAX_INVADERS 1000
#define INVADER_SPEED 10
#define CITY_DEFENSE 100

typedef struct {
    int x;
    int y;
} Point;

typedef struct {
    Point location;
    int defense;
} City;

typedef struct {
    Point location;
    int speed;
} Invader;

City cities[MAX_CITIES];
Invader invaders[MAX_INVADERS];
int num_cities;
int num_invaders;
int max_distances[MAX_DISTANCES];

void init() {
    srand(time(NULL));
    num_cities = rand() % MAX_CITIES + 1;
    num_invaders = rand() % MAX_INVADERS + 1;

    for (int i = 0; i < num_cities; i++) {
        cities[i].location.x = rand() % 1000;
        cities[i].location.y = rand() % 1000;
        cities[i].defense = CITY_DEFENSE;
    }

    for (int i = 0; i < num_invaders; i++) {
        invaders[i].location.x = -1000;
        invaders[i].location.y = -1000;
        invaders[i].speed = INVADER_SPEED;
    }
}

void calculate_distances() {
    for (int i = 0; i < num_cities; i++) {
        for (int j = 0; j < num_invaders; j++) {
            int dx = abs(cities[i].location.x - invaders[j].location.x);
            int dy = abs(cities[i].location.y - invaders[j].location.y);
            int distance = dx + dy;

            if (distance <= MAX_DISTANCES) {
                max_distances[distance]++;
            }
        }
    }
}

void print_results() {
    printf("Number of Cities: %d\n", num_cities);
    printf("Number of Invaders: %d\n", num_invaders);

    printf("\nProbability of Invasion:\n");
    for (int i = 1; i <= MAX_DISTANCES; i++) {
        if (max_distances[i] > 0) {
            printf("%d: %.2f%%\n", i, (float)max_distances[i] / (num_cities * num_invaders) * 100);
        }
    }
}

int main() {
    init();
    calculate_distances();
    print_results();

    return 0;
}