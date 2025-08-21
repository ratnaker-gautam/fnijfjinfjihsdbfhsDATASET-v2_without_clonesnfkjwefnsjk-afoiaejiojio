//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_YEARS 100
#define PROBABILITY_OF_INVASION 0.01

struct alien {
    char name[20];
    int invasion_year;
    int invasion_probability;
};

int main() {
    srand(time(NULL));
    struct alien aliens[MAX_ALIENS];
    int num_aliens = 0;
    int year = 0;
    int total_invasions = 0;

    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("We will simulate %d years of potential alien invasions.\n", MAX_YEARS);

    while (year < MAX_YEARS && num_aliens < MAX_ALIENS) {
        printf("Year %d: No alien invasions yet.\n", year);

        if (rand() % 100 < PROBABILITY_OF_INVASION) {
            aliens[num_aliens].invasion_year = year;
            aliens[num_aliens].invasion_probability = rand() % 100;
            num_aliens++;
        }

        year++;
    }

    if (num_aliens == 0) {
        printf("No alien invasions occurred in the simulated %d years.\n", MAX_YEARS);
    } else {
        printf("Alien invasions occurred in the following years:\n");
        for (int i = 0; i < num_aliens; i++) {
            printf("- %s in year %d with a probability of %d%%\n", aliens[i].name, aliens[i].invasion_year, aliens[i].invasion_probability);
            total_invasions++;
        }

        double average_probability = (double) total_invasions / num_aliens;
        printf("The average probability of an alien invasion was %.2f%%\n", average_probability);
    }

    return 0;
}