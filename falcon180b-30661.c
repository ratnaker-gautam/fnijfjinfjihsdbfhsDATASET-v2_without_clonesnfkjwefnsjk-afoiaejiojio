//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_ATTACKS 1000
#define PLANET_POPULATION 10000000
#define DEFENSE_FACTOR 0.5
#define INVASION_THRESHOLD 0.75

struct alien_attack {
    int year;
    int number_of_aliens;
};

int main() {
    srand(time(NULL));

    int number_of_attacks = 0;
    int number_of_successful_attacks = 0;
    int year = 0;
    int planet_population = PLANET_POPULATION;

    while (planet_population > 0) {
        year++;

        // Check if aliens attack this year
        if (rand() % 2 == 0) {
            number_of_attacks++;

            // Calculate the number of aliens in the attack
            int number_of_aliens = rand() % MAX_ALIENS + 1;

            // Calculate the planet's defense factor
            float defense_factor = (float)planet_population / DEFENSE_FACTOR;

            // Determine if the attack was successful
            if (number_of_aliens > defense_factor) {
                number_of_successful_attacks++;
                planet_population -= number_of_aliens;
            }
        }
    }

    // Calculate the probability of a successful invasion
    float probability = ((float)number_of_successful_attacks / number_of_attacks) * 100;

    if (probability >= INVASION_THRESHOLD) {
        printf("The probability of a successful alien invasion is %.2f%%\n", probability);
    } else {
        printf("The probability of a successful alien invasion is less than %.2f%%\n", INVASION_THRESHOLD);
    }

    return 0;
}