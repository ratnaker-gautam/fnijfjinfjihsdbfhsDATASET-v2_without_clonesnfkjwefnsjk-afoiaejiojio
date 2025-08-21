//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 50
#define MAX_PLANETS 5
#define MAX_EVENT_LENGTH 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    char event[MAX_EVENT_LENGTH];
} Planet;

void initializePlanets(Planet planets[MAX_PLANETS]) {
    strcpy(planets[0].name, "Zyphor");
    strcpy(planets[0].event, "You discover a hidden alien artifact!");
    
    strcpy(planets[1].name, "Qarnus");
    strcpy(planets[1].event, "A space pirate attacks your ship!");
    
    strcpy(planets[2].name, "Helios");
    strcpy(planets[2].event, "You find a lost spaceship and repair it!");
    
    strcpy(planets[3].name, "Xelara");
    strcpy(planets[3].event, "Friendly aliens offer you resources.");
    
    strcpy(planets[4].name, "Megatronis");
    strcpy(planets[4].event, "You encounter a black hole!");  
}

void displayIntroduction() {
    printf("Welcome to the Space Adventure Game!\n");
    printf("You are a space explorer venturing into the unknown.\n");
    printf("Make choices to navigate through various planets and events.\n\n");
}

void displayPlanets(Planet planets[MAX_PLANETS]) {
    printf("Planets to explore:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d. %s\n", i + 1, planets[i].name);
    }
}

void encounterEvent(Planet planet) {
    printf("You've arrived at %s.\n", planet.name);
    printf("%s\n", planet.event);
}

int main() {
    srand(time(NULL));
    Planet planets[MAX_PLANETS];
    
    initializePlanets(planets);
    displayIntroduction();
    
    int choice;
    while (1) {
        displayPlanets(planets);
        
        printf("Choose a planet to explore (1-5) or 0 to exit: ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            printf("Thank you for playing! Safe travels through space!\n");
            break;
        } else if (choice < 1 || choice > MAX_PLANETS) {
            printf("Invalid choice. Please select a planet from 1 to 5.\n");
            continue;
        }

        encounterEvent(planets[choice - 1]);
        printf("\n");
    }
    
    return 0;
}