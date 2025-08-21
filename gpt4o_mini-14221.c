//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_PLANETS 5
#define MAX_EVENTS 3

typedef struct {
    char name[50];
    char events[MAX_EVENTS][100];
} Planet;

Planet planets[MAX_PLANETS];

void initializePlanets() {
    strcpy(planets[0].name, "Xenon");
    strcpy(planets[0].events[0], "You discovered ancient ruins on Xenon!");
    strcpy(planets[0].events[1], "You found a rare mineral that grants enhanced abilities.");
    strcpy(planets[0].events[2], "An alien species offers you friendship.");

    strcpy(planets[1].name, "Zyphyr");
    strcpy(planets[1].events[0], "You encountered hostile robots defending a secret base.");
    strcpy(planets[1].events[1], "You solved a puzzle to unlock alien technology.");
    strcpy(planets[1].events[2], "You met a rogue pilot who challenges you to a race.");

    strcpy(planets[2].name, "Gorath");
    strcpy(planets[2].events[0], "You discovered a thriving alien market.");
    strcpy(planets[2].events[1], "A local tribe offers to share their knowledge with you.");
    strcpy(planets[2].events[2], "You helped a stranded traveler repair their ship.");

    strcpy(planets[3].name, "Thalax");
    strcpy(planets[3].events[0], "You found an abandoned spacecraft with amazing technology.");
    strcpy(planets[3].events[1], "You are ambushed by space pirates!");
    strcpy(planets[3].events[2], "You discover a hidden valley with unknown flora.");

    strcpy(planets[4].name, "Nebulon");
    strcpy(planets[4].events[0], "You get caught in a cosmic storm!");
    strcpy(planets[4].events[1], "You find a distress signal from a lost vessel.");
    strcpy(planets[4].events[2], "You witness breathtaking cosmic phenomena.");
}

void displayWelcomeMessage() {
    printf("Welcome to the Space Adventure!\n");
    printf("Choose your path through the stars and discover their secrets.\n");
}

void displayPlanets() {
    printf("Select a planet to explore:\n");
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%d: %s\n", i + 1, planets[i].name);
    }
}

void explorePlanet(int planetIndex) {
    srand(time(NULL));
    int eventIndex = rand() % MAX_EVENTS;
    printf("You arrive at %s.\n", planets[planetIndex].name);
    printf("Event: %s\n", planets[planetIndex].events[eventIndex]);
}

int main() {
    int chosenPlanet;
    initializePlanets();
    displayWelcomeMessage();

    while (1) {
        displayPlanets();
        printf("Enter the number of the planet you want to explore (0 to exit): ");
        scanf("%d", &chosenPlanet);

        if (chosenPlanet == 0) {
            printf("Thank you for playing! Safe travels through the stars!\n");
            break;
        }
        else if (chosenPlanet > 0 && chosenPlanet <= MAX_PLANETS) {
            explorePlanet(chosenPlanet - 1);
        }
        else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}