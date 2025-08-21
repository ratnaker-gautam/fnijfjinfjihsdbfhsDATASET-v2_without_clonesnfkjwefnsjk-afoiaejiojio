//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ALIENS 100
#define NUM_SATELLITES 25

struct Alien {
    int health;
    int attack_strength;
};

struct Satellite {
    int id;
    int shield_strength;
};

void print_aliens(struct Alien aliens[NUM_ALIENS]) {
    int i;
    printf("Aliens:\n");
    for(i = 0; i < NUM_ALIENS; i++) {
        printf("Alien %d: Health %d, Attack Strength %d\n", i+1, aliens[i].health, aliens[i].attack_strength);
    }
}

void print_satellites(struct Satellite satellites[NUM_SATELLITES]) {
    int i;
    printf("Satellites:\n");
    for(i = 0; i < NUM_SATELLITES; i++) {
        printf("Satellite %d: ID %d, Shield Strength %d\n", i+1, satellites[i].id, satellites[i].shield_strength);
    }
}

void initialize_aliens(struct Alien aliens[NUM_ALIENS]) {
    int i;
    for(i = 0; i < NUM_ALIENS; i++) {
        aliens[i].health = 100;
        aliens[i].attack_strength = rand() % 20 + 50;
    }
}

void initialize_satellites(struct Satellite satellites[NUM_SATELLITES]) {
    int i;
    for(i = 0; i < NUM_SATELLITES; i++) {
        satellites[i].id = i + 1;
        satellites[i].shield_strength = rand() % 50 + 50;
    }
}

void calculate_invasion_probability(struct Alien aliens[NUM_ALIENS], struct Satellite satellites[NUM_SATELLITES]) {
    int i, j, invasion_count = 0;
    srand(time(NULL));
    for(i = 0; i < NUM_ALIENS; i++) {
        for(j = 0; j < NUM_SATELLITES; j++) {
            if(aliens[i].attack_strength > satellites[j].shield_strength) {
                invasion_count++;
                break;
            }
        }
    }
    printf("Invasion Probability: %f%%\n", (float)invasion_count/((NUM_ALIENS * NUM_SATELLITES) * 0.01));
}

int main() {
    struct Alien aliens[NUM_ALIENS];
    struct Satellite satellites[NUM_SATELLITES];

    initialize_aliens(aliens);
    initialize_satellites(satellites);

    print_aliens(aliens);
    print_satellites(satellites);

    calculate_invasion_probability(aliens, satellites);

    return 0;
}