//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: asynchronous
#include <stdio.h>

#define NUM_STARS 100
#define NUM_PLANETS 10

// Struct to represent a star
typedef struct {
    char name[20];
    int size;
    int color;
} Star;

// Struct to represent a planet
typedef struct {
    char name[20];
    int size;
    int color;
    int distance_from_star;
} Planet;

// Function prototypes
void generate_stars(Star stars[]);
void generate_planets(Planet planets[], Star star);
void explore_planet(Planet planet);

int main() {
    Star stars[NUM_STARS];
    Planet planets[NUM_PLANETS];

    // Generate random stars
    generate_stars(stars);

    // Explore each star and its planets
    for (int i = 0; i < NUM_STARS; i++) {
        printf("Exploring star %s:\n", stars[i].name);
        for (int j = 0; j < NUM_PLANETS; j++) {
            generate_planets(planets, stars[i]);
            explore_planet(planets[j]);
        }
    }

    return 0;
}

// Generate random stars
void generate_stars(Star stars[]) {
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i].name[0] = 'S';
        stars[i].name[1] = 'T' + i;
        stars[i].name[2] = '\0';

        stars[i].size = rand() % 10 + 1;
        stars[i].color = rand() % 7;
    }
}

// Generate random planets for a given star
void generate_planets(Planet planets[], Star star) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].name[0] = 'P';
        planets[i].name[1] = 'L' + i;
        planets[i].name[2] = '\0';

        planets[i].size = rand() % 10 + 1;
        planets[i].color = rand() % 7;
        planets[i].distance_from_star = rand() % 100;
    }
}

// Explore a planet
void explore_planet(Planet planet) {
    printf("Exploring planet %s:\n", planet.name);
    printf("Size: %d\n", planet.size);
    printf("Color: %d\n", planet.color);
    printf("Distance from star: %d\n", planet.distance_from_star);
}