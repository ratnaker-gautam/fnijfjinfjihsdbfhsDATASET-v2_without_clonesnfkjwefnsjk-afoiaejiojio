//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_CITIES 100
#define MAX_ABDUCTIONS 1000
#define ABDUCTION_RATE 0.01
#define INVASION_POINTS 100

struct Alien {
    int id;
    int health;
    int strength;
    int intelligence;
    int location;
};

struct City {
    int id;
    int population;
    int defense;
};

int main() {
    srand(time(NULL));

    struct Alien aliens[MAX_ALIENS];
    struct City cities[MAX_CITIES];

    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].id = i;
        aliens[i].health = rand() % 100;
        aliens[i].strength = rand() % 100;
        aliens[i].intelligence = rand() % 100;
        aliens[i].location = -1;
    }

    for (int i = 0; i < MAX_CITIES; i++) {
        cities[i].id = i;
        cities[i].population = rand() % 1000;
        cities[i].defense = rand() % 100;
    }

    int invasions = 0;
    int abductions = 0;

    for (int i = 0; i < MAX_ABDUCTIONS; i++) {
        int alien_id = rand() % MAX_ALIENS;
        int city_id = rand() % MAX_CITIES;

        if (aliens[alien_id].location == city_id) {
            if (cities[city_id].defense < aliens[alien_id].strength) {
                abductions++;
                aliens[alien_id].location = -1;
            }
        } else {
            aliens[alien_id].location = city_id;
        }
    }

    for (int i = 0; i < MAX_CITIES; i++) {
        if (cities[i].defense < INVASION_POINTS) {
            invasions++;
        }
    }

    printf("Invasion probability: %.2f%%\n", (float)invasions / MAX_CITIES * 100.0);
    printf("Abduction rate: %.2f%%\n", (float)abductions / MAX_ABDUCTIONS * 100.0);

    return 0;
}