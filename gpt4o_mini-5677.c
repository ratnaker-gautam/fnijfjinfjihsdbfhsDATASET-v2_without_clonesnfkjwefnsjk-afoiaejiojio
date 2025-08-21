//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PLANETS 10
#define MAX_NAME_LEN 30
#define MAX_EVENTS 100

typedef struct {
    char name[MAX_NAME_LEN];
    char description[256];
    bool visited;
} Planet;

typedef struct {
    int id;
    char description[256];
} Event;

Planet planets[MAX_PLANETS];
Event events[MAX_EVENTS];
int planetCount = 0;
int eventCount = 0;

void addPlanet(const char *name, const char *description) {
    if (planetCount < MAX_PLANETS) {
        strncpy(planets[planetCount].name, name, MAX_NAME_LEN);
        strncpy(planets[planetCount].description, description, 256);
        planets[planetCount].visited = false;
        planetCount++;
    } else {
        printf("Cannot add more planets!\n");
    }
}

void addEvent(int id, const char *description) {
    if (eventCount < MAX_EVENTS) {
        events[eventCount].id = id;
        strncpy(events[eventCount].description, description, 256);
        eventCount++;
    } else {
        printf("Cannot add more events!\n");
    }
}

void viewPlanets() {
    printf("\n--- Available Planets ---\n");
    for (int i = 0; i < planetCount; i++) {
        printf("%d. %s (%s)\n", i + 1, planets[i].name, planets[i].visited ? "Visited" : "Not Visited");
    }
}

void viewEvents() {
    printf("\n--- Space Adventures ---\n");
    for (int i = 0; i < eventCount; i++) {
        printf("Event %d: %s\n", events[i].id, events[i].description);
    }
}

void visitPlanet(int index) {
    if (index >= 0 && index < planetCount) {
        planets[index].visited = true;
        printf("You've visited %s: %s\n", planets[index].name, planets[index].description);
    } else {
        printf("Invalid planet index!\n");
    }
}

void mysteryEncounter(int planetIndex) {
    if (planetIndex == 0) {
        printf("A strange object is found on %s. Do you investigate or leave it?\n", planets[planetIndex].name);
        char choice[10];
        printf("Type 'investigate' or 'leave': ");
        scanf("%s", choice);
        if (strcmp(choice, "investigate") == 0) {
            printf("You found an ancient artifact! What could it mean?\n");
            addEvent(1, "Found an ancient artifact on Planet X!");
        } else {
            printf("You decided to leave it alone, perhaps it was for the best.\n");
        }
    }
}

void queryMystery(int planetIndex) {
    if (planets[planetIndex].visited) {
        printf("You've already solved this mystery on %s!\n", planets[planetIndex].name);
        return;
    }
    mysteryEncounter(planetIndex);
}

void initializePlanets() {
    addPlanet("Planet X", "A cold and desolate place, rumored to hide secrets of the cosmos.");
    addPlanet("Planet Y", "A lush and vibrant world, filled with strange creatures.");
    addPlanet("Planet Z", "A planet of electric storms and endless night.");
}

int main() {
    printf("Welcome to the Galactic Adventures of Sherlock Holmes!\n\n");
    initializePlanets();
    
    int command;
    do {
        viewPlanets();
        printf("\nSelect a planet to visit (1-%d) or 0 to exit: ", planetCount);
        scanf("%d", &command);
        
        if (command > 0 && command <= planetCount) {
            visitPlanet(command - 1);
            queryMystery(command - 1);
            viewEvents();
        } else if (command != 0) {
            printf("Invalid choice. Please try again.\n");
        }
    } while (command != 0);

    printf("Thank you for joining the adventure! Safe travels, detective!\n");
    return 0;
}