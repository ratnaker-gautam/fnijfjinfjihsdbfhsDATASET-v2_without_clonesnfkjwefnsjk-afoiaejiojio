//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PLANETS 5
#define MAX_NAME_LENGTH 50
#define MAX_DESC_LENGTH 256
#define TRUE 1
#define FALSE 0

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESC_LENGTH];
    int visited;
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    Planet planets[MAX_PLANETS];
    int num_planets;
} Spaceship;

void initialize_spaceship(Spaceship *ship, const char *name) {
    strncpy(ship->name, name, MAX_NAME_LENGTH);
    ship->num_planets = 0;
}

void add_planet(Spaceship *ship, const char *name, const char *description) {
    if (ship->num_planets < MAX_PLANETS) {
        strncpy(ship->planets[ship->num_planets].name, name, MAX_NAME_LENGTH);
        strncpy(ship->planets[ship->num_planets].description, description, MAX_DESC_LENGTH);
        ship->planets[ship->num_planets].visited = FALSE;
        ship->num_planets++;
    } else {
        printf("No more planets can be added!\n");
    }
}

void visit_planet(Spaceship *ship, int idx) {
    if (idx < 0 || idx >= ship->num_planets) {
        printf("Invalid planet index!\n");
        return;
    }
    if (!ship->planets[idx].visited) {
        ship->planets[idx].visited = TRUE;
        printf("Visiting Planet: %s\nDescription: %s\n", ship->planets[idx].name, ship->planets[idx].description);
    } else {
        printf("Already visited %s!\n", ship->planets[idx].name);
    }
}

void display_planets(Spaceship *ship) {
    printf("Planets in Spaceship %s:\n", ship->name);
    for (int i = 0; i < ship->num_planets; i++) {
        printf("%d. %s - %s [%s]\n", i + 1, ship->planets[i].name, ship->planets[i].description,
               ship->planets[i].visited ? "Visited" : "Not Visited");
    }
}

void starcrossed_lovers() {
    printf("\nIn a galaxy far away, two lovers,\n"
           "Intersected in a realm of planets.\n"
           "Their love bound by destiny's hands,\n"
           "Yet divided by the abyss of space.\n");
}

void love_story() {
    printf("\nAs they ventured across stars so bright,\n"
           "Thou met the stars that dazzled their sight.\n"
           "In the silent void, whispers were shared,\n"
           "Yet the cosmos, cruel, made love impaired.\n");
}

int main() {
    Spaceship romeo, juliet;
    initialize_spaceship(&romeo, "Romeo's Starship");
    initialize_spaceship(&juliet, "Juliet's Starship");

    add_planet(&romeo, "Montague Moon", "A tranquil dark side adorned with luminescent flora.");
    add_planet(&romeo, "Verona Vortex", "A beautiful but stormy planet filled with dreams.");
    add_planet(&juliet, "Capulet Cloud", "A charming vaporous world flecked with radiant gems.");
    add_planet(&juliet, "Star-Crossed Realm", "An enchanting dimension where fate intertwines lovers.");

    starcrossed_lovers();

    // Navigation and visits
    display_planets(&romeo);
    visit_planet(&romeo, 0); // Romeo visits Montague Moon

    display_planets(&juliet);
    visit_planet(&juliet, 1); // Juliet visits Capulet Cloud

    love_story();

    printf("\nAs they traversed the celestial paths,\nThey vowed to meet amidst the twilight blooms.\n"
           "Yet, the universe whispered, 'Fate shall decide,\"\nTheir love story, written in the cosmos wide.\n");

    visit_planet(&romeo, 1); // Romeo visits Verona Vortex
    visit_planet(&juliet, 0); // Juliet visits Capulet Cloud again

    printf("\nIn time-etched space their hearts did ache,\n"
           "Bound by the stars, their hearts to break.\n"
           "Yet, in their journeys, hope gleamed bright,\n"
           "In the name of love, they’ll win this fight.\n");

    return 0;
}