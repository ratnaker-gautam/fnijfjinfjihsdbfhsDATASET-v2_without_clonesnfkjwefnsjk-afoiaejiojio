//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PLANETS 10
#define MAX_EVENTS 5

typedef struct {
    char name[30];
    int alienTechnologyLevel; // 1 to 10
    float distanceFromEarth;  // in light years
    int intelligence;          // 1 to 100
} Planet;

typedef struct {
    char name[30];
    int occurrences;          // number of sightings
    int threatLevel;         // 1 to 10
} Event;

void initializePlanets(Planet planets[], int numPlanets);
void initializeEvents(Event events[], int numEvents);
void calculateAlienInvasionProbability(Planet planet, Event event);
void displayProbability(float probability, const char *planetName, const char *eventName);

int main() {
    srand(time(NULL));

    Planet planets[MAX_PLANETS];
    Event events[MAX_EVENTS];
    
    initializePlanets(planets, MAX_PLANETS);
    initializeEvents(events, MAX_EVENTS);

    printf("Welcome to the Alien Invasion Probability Calculator!\n");
    printf("Assess the threat from different planets based on events.\n");

    for (int i = 0; i < MAX_PLANETS; i++) {
        for (int j = 0; j < MAX_EVENTS; j++) {
            calculateAlienInvasionProbability(planets[i], events[j]);
        }
    }

    return 0;
}

void initializePlanets(Planet planets[], int numPlanets) {
    const char *names[] = {
        "Zylox", "Terragon", "Klystra", "Vortan", 
        "Xylendar", "Grothar", "Plutaria", "Zorbath", 
        "Detronix", "Gorgon"
    };

    for (int i = 0; i < numPlanets; i++) {
        snprintf(planets[i].name, 30, "%s", names[i]);
        planets[i].alienTechnologyLevel = rand() % 10 + 1;
        planets[i].distanceFromEarth = (float)(rand() % 100) + 1; // Light years
        planets[i].intelligence = rand() % 100 + 1; // 1-100
    }
}

void initializeEvents(Event events[], int numEvents) {
    const char *eventNames[] = {
        "Fleet Movement",
        "Strange Signals",
        "Abduction Reports",
        "Unexplained Phenomena",
        "Sightings of Advanced Craft"
    };

    for (int i = 0; i < numEvents; i++) {
        snprintf(events[i].name, 30, "%s", eventNames[i]);
        events[i].occurrences = rand() % 100 + 1; // Number of sightings
        events[i].threatLevel = rand() % 10 + 1; // 1-10
    }
}

void calculateAlienInvasionProbability(Planet planet, Event event) {
    float baseProbability = (planet.alienTechnologyLevel / 10.0) * event.threatLevel;
    float distanceFactor = 1.0 / planet.distanceFromEarth;
    float intelligenceFactor = (float)planet.intelligence / 100.0;

    float finalProbability = baseProbability * distanceFactor * intelligenceFactor * 100; // Convert to percentage
    displayProbability(finalProbability, planet.name, event.name);
}

void displayProbability(float probability, const char *planetName, const char *eventName) {
    printf("Probability of invasion from %s during %s: %.2f%%\n", planetName, eventName, probability);
}