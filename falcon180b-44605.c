//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_CITIES 100
#define INVASION_PROBABILITY 0.5

struct alien {
    int x;
    int y;
    int strength;
};

struct city {
    int x;
    int y;
    int population;
    int defense;
};

void init_aliens(struct alien aliens[]) {
    int i;
    for(i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % 1000;
        aliens[i].y = rand() % 1000;
        aliens[i].strength = rand() % 101;
    }
}

void init_cities(struct city cities[]) {
    int i;
    for(i = 0; i < MAX_CITIES; i++) {
        cities[i].x = rand() % 1000;
        cities[i].y = rand() % 1000;
        cities[i].population = rand() % 100000;
        cities[i].defense = rand() % 101;
    }
}

int is_invaded(struct city cities[], int num_cities, struct alien aliens[], int num_aliens) {
    int i;
    for(i = 0; i < num_aliens; i++) {
        int city_index = -1;
        int min_distance = 1000;
        int x = aliens[i].x;
        int y = aliens[i].y;
        int strength = aliens[i].strength;
        int max_strength = strength * INVASION_PROBABILITY;
        for(int j = 0; j < num_cities; j++) {
            int dx = cities[j].x - x;
            int dy = cities[j].y - y;
            int distance = dx * dx + dy * dy;
            if(distance < min_distance && cities[j].defense <= max_strength) {
                min_distance = distance;
                city_index = j;
            }
        }
        if(city_index!= -1) {
            cities[city_index].population -= strength;
            if(cities[city_index].population <= 0) {
                return 1;
            }
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    struct alien aliens[MAX_ALIENS];
    init_aliens(aliens);
    struct city cities[MAX_CITIES];
    init_cities(cities);
    int num_aliens = rand() % MAX_ALIENS + 1;
    int num_cities = rand() % MAX_CITIES + 1;
    int invasion_probability = rand() % 101;
    if(invasion_probability < INVASION_PROBABILITY * 100) {
        printf("Invasion successful!\n");
    } else {
        printf("Invasion failed.\n");
    }
    return 0;
}