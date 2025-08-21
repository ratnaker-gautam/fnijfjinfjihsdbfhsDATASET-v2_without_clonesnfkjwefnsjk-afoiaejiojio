//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_YEARS 1000
#define MAX_EVENTS 100
#define MAX_CHARACTERS 50

typedef struct {
    int year;
    char event[MAX_CHARACTERS];
} Event;

typedef struct {
    int year;
    char name[MAX_CHARACTERS];
} Character;

Event events[MAX_EVENTS];
Character characters[MAX_CHARACTERS];

int numEvents = 0;
int numCharacters = 0;

void addEvent(int year, char* event) {
    events[numEvents].year = year;
    strcpy(events[numEvents].event, event);
    numEvents++;
}

void addCharacter(int year, char* name) {
    characters[numCharacters].year = year;
    strcpy(characters[numCharacters].name, name);
    numCharacters++;
}

void printEvents() {
    for (int i = 0; i < numEvents; i++) {
        printf("%d: %s\n", events[i].year, events[i].event);
    }
}

void printCharacters() {
    for (int i = 0; i < numCharacters; i++) {
        printf("%d: %s\n", characters[i].year, characters[i].name);
    }
}

int main() {
    addEvent(2020, "COVID-19 Pandemic");
    addEvent(2021, "Biden Inauguration");
    addEvent(2022, "Mars Rover Landing");
    addEvent(2023, "First Human Mars Mission");
    addEvent(2024, "Olympics in Paris");
    addEvent(2025, "Artificial Intelligence Singularity");

    addCharacter(2020, "John");
    addCharacter(2021, "Sarah");
    addCharacter(2022, "David");
    addCharacter(2023, "Emily");
    addCharacter(2024, "Alice");
    addCharacter(2025, "Bob");

    printEvents();
    printCharacters();

    return 0;
}