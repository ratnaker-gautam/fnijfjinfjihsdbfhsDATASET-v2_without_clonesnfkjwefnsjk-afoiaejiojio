//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 1000
#define MAX_ALIENS 1000
#define PLANET_RADIUS 6371.0 // Earth's radius in km

struct planet {
    char name[50];
    double distance_from_earth;
};

struct alien {
    char name[50];
    int intelligence;
    int aggression;
    int technology;
};

double calculate_probability(struct planet *planets, int num_planets, struct alien *aliens, int num_aliens) {
    double probability = 0.0;
    int i, j;

    for (i = 0; i < num_planets; i++) {
        for (j = 0; j < num_aliens; j++) {
            double distance = sqrt(pow(planets[i].distance_from_earth, 2) + pow(aliens[j].intelligence, 2) + pow(aliens[j].aggression, 2) + pow(aliens[j].technology, 2));
            probability += 1 / distance;
        }
    }

    return probability;
}

int main() {
    srand(time(NULL));

    struct planet planets[MAX_PLANETS];
    int num_planets = 0;
    struct alien aliens[MAX_ALIENS];
    int num_aliens = 0;

    printf("Enter the number of planets: ");
    scanf("%d", &num_planets);

    for (int i = 0; i < num_planets; i++) {
        printf("Enter the name of planet %d: ", i + 1);
        scanf("%s", planets[i].name);
        printf("Enter the distance of planet %s from Earth in km: ", planets[i].name);
        scanf("%lf", &planets[i].distance_from_earth);
    }

    printf("Enter the number of aliens: ");
    scanf("%d", &num_aliens);

    for (int i = 0; i < num_aliens; i++) {
        printf("Enter the name of alien %d: ", i + 1);
        scanf("%s", aliens[i].name);
        printf("Enter the intelligence of alien %s on a scale of 1 to 10: ", aliens[i].name);
        scanf("%d", &aliens[i].intelligence);
        printf("Enter the aggression of alien %s on a scale of 1 to 10: ", aliens[i].name);
        scanf("%d", &aliens[i].aggression);
        printf("Enter the technology level of alien %s on a scale of 1 to 10: ", aliens[i].name);
        scanf("%d", &aliens[i].technology);
    }

    double probability = calculate_probability(planets, num_planets, aliens, num_aliens);

    printf("The probability of an alien invasion is %.2lf%%\n", probability * 100);

    return 0;
}