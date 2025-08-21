//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLANETS 10
#define MAX_FEATURES 5

typedef struct {
    char name[50];
    char features[MAX_FEATURES][100];
    int feature_count;
} Planet;

typedef struct {
    char name[50];
    Planet planets[MAX_PLANETS];
    int planet_count;
} Galaxy;

void init_planet(Planet *planet, const char *name) {
    strcpy(planet->name, name);
    planet->feature_count = 0;
}

void add_feature(Planet *planet, const char *feature) {
    if (planet->feature_count < MAX_FEATURES) {
        strcpy(planet->features[planet->feature_count++], feature);
    } else {
        printf("Cannot add more features to planet %s\n", planet->name);
    }
}

void init_galaxy(Galaxy *galaxy, const char *name) {
    strcpy(galaxy->name, name);
    galaxy->planet_count = 0;
}

void add_planet(Galaxy *galaxy, const char *name) {
    if (galaxy->planet_count < MAX_PLANETS) {
        init_planet(&galaxy->planets[galaxy->planet_count++], name);
    } else {
        printf("Cannot add more planets to galaxy %s\n", galaxy->name);
    }
}

void display_planet_info(Planet planet) {
    printf("Planet: %s\n", planet.name);
    printf("Features:\n");
    for (int i = 0; i < planet.feature_count; i++) {
        printf("  - %s\n", planet.features[i]);
    }
}

void display_galaxy_info(Galaxy galaxy) {
    printf("Galaxy: %s\n", galaxy.name);
    printf("Planets:\n");
    for (int i = 0; i < galaxy.planet_count; i++) {
        display_planet_info(galaxy.planets[i]);
    }
}

void configure_galaxy(Galaxy *galaxy) {
    int n;
    char buffer[100];

    printf("Enter number of planets to add to galaxy %s: ", galaxy->name);
    scanf("%d", &n);
    for (int i = 0; i < n; i++) {
        printf("Enter name of planet %d: ", i + 1);
        scanf("%s", buffer);
        add_planet(galaxy, buffer);
        
        int m;
        printf("How many features for planet %s? ", buffer);
        scanf("%d", &m);
        for (int j = 0; j < m; j++) {
            printf("Enter feature %d for planet %s: ", j + 1, buffer);
            scanf("%s", buffer);
            add_feature(&galaxy->planets[galaxy->planet_count - 1], buffer);
        }
    }
}

int main() {
    Galaxy myGalaxy;
    init_galaxy(&myGalaxy, "Andromeda");

    configure_galaxy(&myGalaxy);
    
    display_galaxy_info(myGalaxy);
    
    return 0;
}