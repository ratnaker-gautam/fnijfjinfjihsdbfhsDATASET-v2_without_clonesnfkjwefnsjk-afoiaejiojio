//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50
#define MAX_PLANETS 2

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_NAME_LENGTH];
} Planet;

typedef struct {
    char name[MAX_NAME_LENGTH];
    char homePlanet[MAX_NAME_LENGTH];
} Alien;

void displayPlanets(Planet planets[], int count);
void encounterAlien(Alien alien);
void saveToUniverse(const char* filename, Alien alien);
void loadFromUniverse(const char* filename, Alien* alien);
void adventure(Alien *alien, Planet planets[]);

int main() {
    Planet planets[MAX_PLANETS] = {
        {"Verona", "A lush planet filled with vibrant flora and soft glowing fauna."},
        {"Mantua", "A harsh, rocky world with twinkling crystal formations set against a dark sky."}
    };

    Alien scuba = {"Zara", "Verona"};
    Alien lucha = {"Julio", "Mantua"};

    printf("In this galaxy, the planets of %s and %s are divided by an age-old feud.\n", planets[0].name, planets[1].name);
    printf("Yet, from the shadows, love blooms between %s of %s and %s of %s.\n", scuba.name, scuba.homePlanet, lucha.name, lucha.homePlanet);
    printf("A journey awaits them, to bridge the divide!\n\n");

    adventure(&scuba, planets);
    adventure(&lucha, planets);

    printf("\nTo commemorate their love, they have written their tale:\n");
    saveToUniverse("universe.txt", scuba);
    loadFromUniverse("universe.txt", &lucha);
    
    return 0;
}

void displayPlanets(Planet planets[], int count) {
    printf("The planets in the galaxy are:\n");
    for (int i = 0; i < count; i++) {
        printf("- %s: %s\n", planets[i].name, planets[i].description);
    }
}

void encounterAlien(Alien alien) {
    printf("Encounter! %s from %s appears.\n", alien.name, alien.homePlanet);
}

void saveToUniverse(const char* filename, Alien alien) {
    FILE *file = fopen(filename, "w");
    if (file != NULL) {
        fprintf(file, "Love note from %s:\n", alien.name);
        fprintf(file, "Even though our worlds are distant, my heart beats only for you.\n");
        fprintf(file, "Forever entwined, Zara from Verona and Julio from Mantua.\n");
        fclose(file);
        printf("Their tale has been inscribed in the cosmos!\n");
    } else {
        printf("Failed to write to the universe.\n");
    }
}

void loadFromUniverse(const char* filename, Alien* alien) {
    FILE *file = fopen(filename, "r");
    if (file != NULL) {
        char line[256];
        printf("Reading from cosmic scroll:\n");
        while (fgets(line, sizeof(line), file)) {
            printf("%s", line);
        }
        fclose(file);
    } else {
        printf("The love note could not be found in space.\n");
    }
}

void adventure(Alien *alien, Planet planets[]) {
    printf("%s begins their journey across the stars.\n", alien->name);
    displayPlanets(planets, MAX_PLANETS);
    
    for(int i = 0; i < MAX_PLANETS; i++) {
        encounterAlien(*alien);
        printf("%s travels bravely to %s.\n\n", alien->name, planets[i].name);
        
        if (strcmp(alien->homePlanet, "Verona") == 0 && strcmp(planets[i].name, "Mantua") == 0) {
            printf("%s reflects: \"My love, I must bridge this divide!\"\n", alien->name);
        } else if (strcmp(alien->homePlanet, "Mantua") == 0 && strcmp(planets[i].name, "Verona") == 0) {
            printf("%s sighs: \"Though the stones be fierce, my heart yearns for her!\"\n", alien->name);
        }
        
        printf("\n");
    }
}