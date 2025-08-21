//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_STARS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    double probability;
} AlienSpecies;

AlienSpecies alien_species[MAX_STARS];

void generate_alien_names() {
    for (int i = 0; i < MAX_STARS; i++) {
        sprintf(alien_species[i].name, "Love%d", i + 1);
    }
}

void calculate_probability(double distance_light_years, double star_luminosity) {
    double probability = pow(distance_light_years, 2) * star_luminosity / (pow(10.4, 2) * pow(2.5, 6));
    alien_species[0].probability = probability;
}

int main() {
    srand(time(NULL));
    generate_alien_names();

    printf("Welcome to the Romantic Alien Invasion Probability Calculator!\n");

    for (int i = 0; i < MAX_STARS; i++) {
        double distance_light_years = (double) rand() / RAND_MAX * 10.0;
        double star_luminosity = (double) rand() / RAND_MAX * 1.0;

        printf("Star %s:\n", alien_species[i].name);
        calculate_probability(distance_light_years, star_luminosity);
        printf("Probability of love invasion: %.2f\n", alien_species[i].probability);
    }

    double my_probability = 0.0;
    int favorite_star = 0;

    for (int i = 0; i < MAX_STARS; i++) {
        if (alien_species[i].probability > my_probability) {
            my_probability = alien_species[i].probability;
            favorite_star = i;
        }
    }

    printf("My favorite star, %s, has the highest probability of love invasion: %.2f\n", alien_species[favorite_star].name, my_probability);

    return 0;
}