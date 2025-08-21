//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_NAME_LEN 30
#define MAX_DESC_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    int has_resources;
} Planet;

typedef struct {
    char name[MAX_NAME_LEN];
    Planet planets[MAX_PLANETS];
    int num_planets;
} Spacecraft;

void init_planet(Planet *p, const char *name, const char *description, int resources) {
    strncpy(p->name, name, MAX_NAME_LEN);
    strncpy(p->description, description, MAX_DESC_LEN);
    p->has_resources = resources;
}

void init_spacecraft(Spacecraft *s, const char *name) {
    strncpy(s->name, name, MAX_NAME_LEN);
    s->num_planets = 0;
}

void add_planet(Spacecraft *s, const char *name, const char *description, int resources) {
    if (s->num_planets < MAX_PLANETS) {
        init_planet(&s->planets[s->num_planets], name, description, resources);
        s->num_planets++;
    } else {
        printf("Maximum number of planets reached!\n");
    }
}

void explore_planet(Spacecraft *s, int planet_index) {
    if (planet_index >= 0 && planet_index < s->num_planets) {
        Planet *p = &s->planets[planet_index];
        printf("Exploring %s...\n", p->name);
        printf("%s\n", p->description);
        if (p->has_resources) {
            printf("Resources found on %s!\n", p->name);
        } else {
            printf("No resources on %s.\n", p->name);
        }
    } else {
        printf("Invalid planet index.\n");
    }
}

int random_resource() {
    return rand() % 2; // 0 or 1
}

void print_spacecraft(Spacecraft *s) {
    printf("Spacecraft Name: %s\n", s->name);
    printf("Planets available for exploration:\n");
    for (int i = 0; i < s->num_planets; i++) {
        printf("  %d: %s\n", i, s->planets[i].name);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    Spacecraft spacecraft;
    init_spacecraft(&spacecraft, "Elysium Voyager");

    // Adding planets to our spacecraft
    add_planet(&spacecraft, "Zephyr", "A windy planet with breathtaking views.", random_resource());
    add_planet(&spacecraft, "Titania", "An ice-covered world that glows blue.", random_resource());
    add_planet(&spacecraft, "Inferno", "A planet of fire and earthquakes.", random_resource());
    add_planet(&spacecraft, "Nimbus", "A planet shrouded in dense fog.", random_resource());
    add_planet(&spacecraft, "Gaia", "An earth-like paradise lush with vegetation.", random_resource());

    // Explore the planets
    print_spacecraft(&spacecraft);

    int choice;
    while (1) {
        printf("Enter the planet index to explore (0 to %d), or -1 to exit: ", spacecraft.num_planets - 1);
        scanf("%d", &choice);
        if (choice == -1) {
            break;
        }
        explore_planet(&spacecraft, choice);
    }

    printf("Thank you for exploring with %s!\n", spacecraft.name);
    return 0;
}