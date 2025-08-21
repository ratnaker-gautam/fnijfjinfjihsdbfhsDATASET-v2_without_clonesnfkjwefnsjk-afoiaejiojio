//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ALIENS 100
#define NUM_HUMANS 1000
#define ALIEN_INVASION_PROBABILITY 0.01

struct Alien {
    int id;
    int strength;
    int weakness;
};

struct Human {
    int id;
    int intelligence;
    int defense;
};

void generate_aliens(struct Alien aliens[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].id = i + 1;
        aliens[i].strength = rand() % 100;
        aliens[i].weakness = rand() % 100;
    }
}

void generate_humans(struct Human humans[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_HUMANS; i++) {
        humans[i].id = i + 1;
        humans[i].intelligence = rand() % 100;
        humans[i].defense = rand() % 100;
    }
}

int calculate_invasion_probability(struct Alien aliens[], struct Human humans[]) {
    int total_strength = 0;
    int total_weakness = 0;

    for (int i = 0; i < NUM_ALIENS; i++) {
        total_strength += aliens[i].strength;
        total_weakness += aliens[i].weakness;
    }

    int total_intelligence = 0;
    int total_defense = 0;

    for (int i = 0; i < NUM_HUMANS; i++) {
        total_intelligence += humans[i].intelligence;
        total_defense += humans[i].defense;
    }

    int probability = 0;

    for (int i = 0; i < NUM_ALIENS; i++) {
        for (int j = 0; j < NUM_HUMANS; j++) {
            if (aliens[i].strength > humans[j].defense) {
                probability += ALIEN_INVASION_PROBABILITY;
            } else if (aliens[i].weakness < humans[j].intelligence) {
                probability -= ALIEN_INVASION_PROBABILITY;
            }
        }
    }

    return probability;
}

int main() {
    struct Alien aliens[NUM_ALIENS];
    struct Human humans[NUM_HUMANS];

    generate_aliens(aliens);
    generate_humans(humans);

    int invasion_probability = calculate_invasion_probability(aliens, humans);

    if (invasion_probability > 0) {
        printf("The aliens have a %.2f%% chance of invading Earth.\n", invasion_probability * 100);
    } else if (invasion_probability < 0) {
        printf("The aliens have a %.2f%% chance of being repelled by humans.\n", invasion_probability * 100);
    } else {
        printf("It's a tie! The outcome is uncertain.\n");
    }

    return 0;
}