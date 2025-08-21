//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 100
#define MAX_YEARS 1000

struct alien {
    int type;
    int technology;
    int hostility;
    int population;
};

struct alien aliens[MAX_ALIENS];
int num_aliens;

int get_random_technology() {
    return rand() % 10 + 1;
}

int get_random_hostility() {
    return rand() % 3 + 1;
}

void print_alien(struct alien alien) {
    printf("Type: %d\n", alien.type);
    printf("Technology: %d\n", alien.technology);
    printf("Hostility: %d\n", alien.hostility);
    printf("Population: %d\n\n", alien.population);
}

void generate_aliens() {
    srand(time(NULL));
    num_aliens = rand() % MAX_ALIENS + 1;
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].type = rand() % 10 + 1;
        aliens[i].technology = get_random_technology();
        aliens[i].hostility = get_random_hostility();
        aliens[i].population = rand() % 1000 + 1;
    }
}

int main() {
    generate_aliens();
    printf("Number of Aliens: %d\n\n", num_aliens);
    int invasion_probability = 0;
    for (int i = 0; i < num_aliens; i++) {
        if (aliens[i].hostility > 2) {
            invasion_probability++;
        }
    }
    invasion_probability *= 100;
    printf("Invasion Probability: %d%%\n", invasion_probability);
    return 0;
}