//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PLANETS 5
#define MAX_EVENTS 10
#define MAX_DESC 100

typedef struct {
    char name[20];
    float distance; // Distance from Earth in light years
    char description[MAX_DESC];
} Planet;

typedef struct {
    char event[50];
} SpaceEvent;

void initializePlanets(Planet planets[]) {
    strncpy(planets[0].name, "Zyphor", sizeof(planets[0].name));
    planets[0].distance = 4.3;
    strncpy(planets[0].description, "A planet known for its purple skies and sapphire oceans.", sizeof(planets[0].description));

    strncpy(planets[1].name, "Orionis", sizeof(planets[1].name));
    planets[1].distance = 7.5;
    strncpy(planets[1].description, "Home to the ancient race of skilled engineers.", sizeof(planets[1].description));

    strncpy(planets[2].name, "Kiron", sizeof(planets[2].name));
    planets[2].distance = 12.1;
    strncpy(planets[2].description, "Covered in dense jungles and mysterious creatures.", sizeof(planets[2].description));

    strncpy(planets[3].name, "Axon VII", sizeof(planets[3].name));
    planets[3].distance = 20.3;
    strncpy(planets[3].description, "A desert planet rich in rare minerals.", sizeof(planets[3].description));

    strncpy(planets[4].name, "Vesta Prime", sizeof(planets[4].name));
    planets[4].distance = 15.4;
    strncpy(planets[4].description, "Known for its floating crystal cities and advanced technology.", sizeof(planets[4].description));
}

void generateRandomEvents(SpaceEvent events[]) {
    const char *eventList[MAX_EVENTS] = {
        "Encounter with alien traders.", 
        "Asteroid belt ahead, navigate carefully.", 
        "A strange signal is detected.", 
        "Space pirates spotted nearby.", 
        "Finding a derelict spaceship.", 
        "Unexpected solar flare in your path.", 
        "Resource gathering in a nearby asteroid.",
        "Time distortion warp zone encountered.",
        "Mysterious energy readings from an unknown source.",
        "Drifting into a nebula, reduced visibility."
    };

    srand(time(NULL));
    for(int i = 0; i < MAX_EVENTS; i++) {
        int randomIndex = rand() % MAX_EVENTS;
        strncpy(events[i].event, eventList[randomIndex], sizeof(events[i].event));
    }
}

void displayJourney(Planet planet) {
    printf("You are approaching the planet: %s\n", planet.name);
    printf("Distance from Earth: %.1f light years\n", planet.distance);
    printf("Description: %s\n\n", planet.description);
}

void displayEvent(SpaceEvent event) {
    printf("Event: %s\n", event.event);
}

int main() {
    Planet planets[MAX_PLANETS];
    SpaceEvent events[MAX_EVENTS];
    initializePlanets(planets);
    generateRandomEvents(events);

    printf("Welcome to the Galactic Expedition!\n");
    printf("You will visit various planets and encounter random events in space.\n\n");

    for(int i = 0; i < MAX_PLANETS; i++) {
        displayJourney(planets[i]);
        printf("Random Events:\n");
        
        for(int j = 0; j < 3; j++) { // Display 3 random events for each planet
            displayEvent(events[rand() % MAX_EVENTS]);
        }

        printf("---------------------------------------------------\n");
    }

    printf("You've completed your journey through the cosmos.\n");
    return 0;
}