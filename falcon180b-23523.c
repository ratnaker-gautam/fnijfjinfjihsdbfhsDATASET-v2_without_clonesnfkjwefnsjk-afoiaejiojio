//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ALIENS 1000
#define NUM_ATTACKS 1000
#define NUM_COUNTRIES 200
#define PROBABILITY_THRESHOLD 0.5

struct country {
    char name[50];
    int population;
    int military_strength;
};

void generate_countries(struct country* countries) {
    for (int i = 0; i < NUM_COUNTRIES; i++) {
        sprintf(countries[i].name, "Country %d", i+1);
        countries[i].population = rand() % 1000000 + 1000000;
        countries[i].military_strength = rand() % 1000 + 1000;
    }
}

int is_successful_attack(int alien_strength, int country_strength) {
    return (alien_strength > country_strength);
}

int is_invasion_successful(struct country* countries, int num_aliens, int num_attacks) {
    int successful_attacks = 0;
    for (int i = 0; i < num_attacks; i++) {
        int country_index = rand() % NUM_COUNTRIES;
        if (is_successful_attack(num_aliens, countries[country_index].military_strength)) {
            successful_attacks++;
        }
    }
    return (successful_attacks >= (num_attacks * PROBABILITY_THRESHOLD));
}

int main() {
    srand(time(NULL));

    struct country countries[NUM_COUNTRIES];
    generate_countries(countries);

    int num_aliens = NUM_ALIENS;
    int num_attacks = NUM_ATTACKS;

    while (!is_invasion_successful(countries, num_aliens, num_attacks)) {
        num_aliens *= 2;
        num_attacks *= 2;
    }

    printf("The aliens will successfully invade Earth with %d aliens and %d attacks.\n", num_aliens, num_attacks);

    return 0;
}