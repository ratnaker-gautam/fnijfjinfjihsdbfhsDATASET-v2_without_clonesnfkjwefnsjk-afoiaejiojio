//GPT-4o-mini DATASET v1.0 Category: Procedural Space Adventure ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_EVENTS 5
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char faction[MAX_NAME_LENGTH];
} Character;

typedef struct {
    int event_id;
    char description[256];
} SpaceEvent;

void initializeCharacters(Character *romeo, Character *juliet) {
    strcpy(romeo->name, "Romeo");
    strcpy(romeo->faction, "Montague");
    strcpy(juliet->name, "Juliet");
    strcpy(juliet->faction, "Capulet");
}

void displayEvent(SpaceEvent event) {
    printf("Event %d: %s\n", event.event_id, event.description);
}

SpaceEvent generateRandomEvent() {
    SpaceEvent event;
    event.event_id = rand() % 1000;
    switch (rand() % MAX_EVENTS) {
        case 0:
            strcpy(event.description, "Encounter a dying star.");
            break;
        case 1:
            strcpy(event.description, "Find an abandoned spaceship.");
            break;
        case 2:
            strcpy(event.description, "Meet a rogue space pirate.");
            break;
        case 3:
            strcpy(event.description, "Discover a hidden asteroid belt.");
            break;
        case 4:
            strcpy(event.description, "Communicate with an alien civilization.");
            break;
        default:
            strcpy(event.description, "Unintended anomaly in space.");
            break;
    }
    return event;
}

void journey(Character romeo, Character juliet) {
    printf("In a galaxy far, far away, two lovers from opposing factions...\n\n");
    printf("%s, the brave Montague, ventures through the stars seeking peace...\n", romeo.name);
    printf("%s, the beautiful Capulet, dreams of defying her family for love...\n", juliet.name);
    
    for (int i = 0; i < 3; i++) {
        SpaceEvent event = generateRandomEvent();
        displayEvent(event);
        printf("They share this moment together, united against the universe...\n");
    }

    printf("\nBut fate is cruel! A messenger arrives with news of war...\n");
    printf("Their love must endure trials of space and time...\n");
}

void tragicEnding() {
    printf("\nIn their final confrontation...\n");
    printf("Both lovers encounter their fate within a cosmic storm...\n");
    printf("With heavy hearts, they make a final decision.\n");
    printf("With one last embrace, they launch themselves into the abyss...\n");
    printf("Their names became legends, echoing through the stars...\n");
    printf("And so, they live on, united eternally in the cosmos...\n");
}

int main() {
    srand(time(0)); // seed the random number generator
    Character romeo, juliet;

    initializeCharacters(&romeo, &juliet);
    journey(romeo, juliet);
    tragicEnding();
    
    return 0;
}