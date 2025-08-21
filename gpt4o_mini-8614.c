//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 5
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int health;
    int fuel;
    int happiness;
} Character;

void initializeCharacter(Character *c, const char *name) {
    strncpy(c->name, name, MAX_NAME_LENGTH);
    c->health = 100;
    c->fuel = 100;
    c->happiness = 50;
}

void displayStatus(Character *c) {
    printf("\nCharacter Status: \n");
    printf("Name: %s\n", c->name);
    printf("Health: %d\n", c->health);
    printf("Fuel: %d\n", c->fuel);
    printf("Happiness: %d\n", c->happiness);
}

void travel(Character *c) {
    int travelDist = rand() % 50 + 1;
    if (c->fuel >= travelDist) {
        c->fuel -= travelDist;
        printf("%s travels %d light-years.\n", c->name, travelDist);
        c->happiness += 10;
    } else {
        printf("%s does not have enough fuel to travel.\n", c->name);
        c->health -= 10;
    }
}

void encounterEvent(Character *c) {
    char *events[MAX_EVENTS] = {
        "You found a starship wreckage and salvaged some fuel!",
        "You encountered a space pirate who stole some of your fuel.",
        "You discovered a new planet full of resources.",
        "You met an old friend who shares wisdom and raises your happiness.",
        "You have a near-fatal crash landing!"
    };
    
    int occurrence = rand() % MAX_EVENTS;
    printf("%s: %s\n", c->name, events[occurrence]);
    
    switch(occurrence) {
        case 0:
            c->fuel += 20; 
            printf("Fuel increased! Current fuel: %d\n", c->fuel);
            break;
        case 1:
            c->fuel -= 30;
            printf("Fuel decreased! Current fuel: %d\n", c->fuel);
            break;
        case 2:
            c->happiness += 15;
            printf("Happiness increased! Current happiness: %d\n", c->happiness);
            break;
        case 3:
            c->happiness += 20;
            printf("Happiness increased by wisdom! Current happiness: %d\n", c->happiness);
            break;
        case 4:
            c->health -= 30;
            printf("Health decreased from crash! Current health: %d\n", c->health);
            break;
    }
}

int main() {
    srand(time(NULL));
    Character romeo, juliet;

    // Initialize Characters
    initializeCharacter(&romeo, "Romeo");
    initializeCharacter(&juliet, "Juliet");

    printf("A tale of love, in the void of stars...\n");
    
    // Play the game
    while (romeo.health > 0 && juliet.health > 0) {
        displayStatus(&romeo);
        displayStatus(&juliet);

        travel(&romeo);
        travel(&juliet);

        encounterEvent(&romeo);
        encounterEvent(&juliet);

        printf("\n--- The stars twinkle above, as fate's hands weave their tale ---\n");
    }

    if (romeo.health <= 0) {
        printf("\nAlas, poor Romeo, lost amongst the stars...\n");
    }

    if (juliet.health <= 0) {
        printf("\nJuliet, forever silent in the cosmos...\n");
    }

    printf("Thus concludes their tragic tale; amidst laughter, love, and the harshness of space.\n");
    return 0;
}