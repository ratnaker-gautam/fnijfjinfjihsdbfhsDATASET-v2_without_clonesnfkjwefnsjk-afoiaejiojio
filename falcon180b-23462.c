//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ATTEMPTS 1000
#define MAX_FLEETS 100

typedef struct {
    int size;
    int strength;
} Fleet;

void init_fleets(Fleet fleets[], int num_fleets) {
    for (int i = 0; i < num_fleets; i++) {
        fleets[i].size = rand() % 101;
        fleets[i].strength = rand() % 101;
    }
}

int calculate_strength(Fleet fleet) {
    return fleet.size * fleet.strength;
}

void attack(Fleet attacker, Fleet defender) {
    int strength_difference = calculate_strength(attacker) - calculate_strength(defender);

    if (strength_difference > 0) {
        printf("The %d ship fleet with a strength of %d has been destroyed by the %d ship fleet with a strength of %d.\n",
               defender.size, calculate_strength(defender), attacker.size, calculate_strength(attacker));
    } else if (strength_difference < 0) {
        printf("The %d ship fleet with a strength of %d has destroyed the %d ship fleet with a strength of %d.\n",
               attacker.size, calculate_strength(attacker), defender.size, calculate_strength(defender));
    } else {
        printf("The %d ship fleet with a strength of %d has engaged the %d ship fleet with a strength of %d.\n",
               attacker.size, calculate_strength(attacker), defender.size, calculate_strength(defender));
    }
}

int main() {
    srand(time(NULL));

    Fleet EarthFleets[MAX_FLEETS];
    init_fleets(EarthFleets, MAX_FLEETS);

    int num_attempts = 0;

    while (num_attempts < MAX_ATTEMPTS) {
        int num_fleets = rand() % MAX_FLEETS + 1;

        for (int i = 0; i < num_fleets; i++) {
            int fleet_size = rand() % 101;
            int fleet_strength = rand() % 101;

            Fleet fleet;
            fleet.size = fleet_size;
            fleet.strength = fleet_strength;

            attack(fleet, EarthFleets[i]);
        }

        num_attempts++;
    }

    return 0;
}