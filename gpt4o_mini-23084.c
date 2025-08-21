//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_CONSPIRACY_LINES 50
#define MAX_LENGTH 256

// Structure to hold parts of conspiracy theories
typedef struct {
    char subjects[MAX_CONSPIRACY_LINES][MAX_LENGTH];
    char verbs[MAX_CONSPIRACY_LINES][MAX_LENGTH];
    char objects[MAX_CONSPIRACY_LINES][MAX_LENGTH];
    char locations[MAX_CONSPIRACY_LINES][MAX_LENGTH];
    char absurdities[MAX_CONSPIRACY_LINES][MAX_LENGTH];
} ConspiracyDB;

// Function to initialize the conspiracy theory database
void initializeConspiracyDB(ConspiracyDB* db) {
    // Sample subjects (who or what)
    strcpy(db->subjects[0], "The government");
    strcpy(db->subjects[1], "Aliens");
    strcpy(db->subjects[2], "Big Pharma");
    strcpy(db->subjects[3], "The media");
    strcpy(db->subjects[4], "Hollywood");

    // Sample verbs (what they're doing)
    strcpy(db->verbs[0], "are controlling");
    strcpy(db->verbs[1], "are hiding");
    strcpy(db->verbs[2], "created");
    strcpy(db->verbs[3], "are experimenting with");
    strcpy(db->verbs[4], "manipulated");

    // Sample objects (what is affected)
    strcpy(db->objects[0], "our minds");
    strcpy(db->objects[1], "weather patterns");
    strcpy(db->objects[2], "human evolution");
    strcpy(db->objects[3], "the food supply");
    strcpy(db->objects[4], "the economy");

    // Sample locations (where this is happening)
    strcpy(db->locations[0], "in Area 51");
    strcpy(db->locations[1], "underneath the Denver Airport");
    strcpy(db->locations[2], "in secret labs across the globe");
    strcpy(db->locations[3], "in plain sight");
    strcpy(db->locations[4], "within our own bodies");

    // Sample absurdities (additional twists)
    strcpy(db->absurdities[0], "and it's all connected to pigeons.");
    strcpy(db->absurdities[1], "while they plan to turn everyone into cows.");
    strcpy(db->absurdities[2], "because we are really living in a simulation.");
    strcpy(db->absurdities[3], "to distract us from the real truth about cats.");
    strcpy(db->absurdities[4], "and they are running out of time to stop it.");
}

// Function to generate a random conspiracy theory
void generateConspiracyTheory(ConspiracyDB* db) {
    int subjectIndex = rand() % 5;
    int verbIndex = rand() % 5;
    int objectIndex = rand() % 5;
    int locationIndex = rand() % 5;
    int absurdityIndex = rand() % 5;

    printf("Conspiracy Theory:\n");
    printf("%s %s %s %s %s\n", 
           db->subjects[subjectIndex],
           db->verbs[verbIndex],
           db->objects[objectIndex],
           db->locations[locationIndex],
           db->absurdities[absurdityIndex]);
}

int main() {
    srand(time(NULL)); // Seed the random number generator

    ConspiracyDB db;
    initializeConspiracyDB(&db);

    char choice;
    do {
        generateConspiracyTheory(&db);
        printf("\nWould you like to generate another conspiracy theory? (y/n): ");
        scanf(" %c", &choice);
    } while (choice == 'y' || choice == 'Y');

    printf("Thank you for using the Conspiracy Theory Generator. Stay curious!\n");

    return 0;
}