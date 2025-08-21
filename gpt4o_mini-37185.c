//GPT-4o-mini DATASET v1.0 Category: Intrusion detection system ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define KINGDOM_SIZE 100
#define SCOUT_SIZE 5
#define ENEMY_SIZE 10

typedef struct {
    char name[30];
    int isIntruder;
} Scout;

typedef struct {
    char name[30];
    int threatLevel; // 1 to 10, where 10 is dire threat
} Enemy;

typedef struct {
    Scout scouts[SCOUT_SIZE];
    Enemy enemies[ENEMY_SIZE];
} Castle;

void initializeCastle(Castle *castle) {
    for (int i = 0; i < SCOUT_SIZE; i++) {
        snprintf(castle->scouts[i].name, 30, "Scout_%d", i + 1);
        castle->scouts[i].isIntruder = 0; // 0 means no intruder
    }

    snprintf(castle->enemies[0].name, 30, "Rogue_Thief");
    castle->enemies[0].threatLevel = 7;

    snprintf(castle->enemies[1].name, 30, "Dark_Hunter");
    castle->enemies[1].threatLevel = 5;

    snprintf(castle->enemies[2].name, 30, "Cunning_Assassin");
    castle->enemies[2].threatLevel = 9;

    snprintf(castle->enemies[3].name, 30, "Villainous_Bandit");
    castle->enemies[3].threatLevel = 3;

    snprintf(castle->enemies[4].name, 30, "Sneaky_Spy");
    castle->enemies[4].threatLevel = 4;

    snprintf(castle->enemies[5].name, 30, "Foul_Sorcerer");
    castle->enemies[5].threatLevel = 8;

    snprintf(castle->enemies[6].name, 30, "Mysterious_Stalker");
    castle->enemies[6].threatLevel = 2;

    snprintf(castle->enemies[7].name, 30, "Evil_Wizard");
    castle->enemies[7].threatLevel = 10;

    snprintf(castle->enemies[8].name, 30, "Dread_Pirate");
    castle->enemies[8].threatLevel = 4;

    snprintf(castle->enemies[9].name, 30, "Wretched_Cutthroat");
    castle->enemies[9].threatLevel = 6;
}

void displayScouts(Castle *castle) {
    printf("The Brave Scouts of the Kingdom:\n");
    for (int i = 0; i < SCOUT_SIZE; i++) {
        printf(" - %s (Intruder Status: %s)\n", 
               castle->scouts[i].name, 
               castle->scouts[i].isIntruder ? "Detected" : "Clear");
    }
}

void displayEnemies(Castle *castle) {
    printf("Enemies Lurking Beyond the Walls:\n");
    for (int i = 0; i < ENEMY_SIZE; i++) {
        printf(" - %s (Threat Level: %d)\n", 
               castle->enemies[i].name, 
               castle->enemies[i].threatLevel);
    }
}

void checkIntruders(Castle *castle) {
    for (int i = 0; i < SCOUT_SIZE; i++) {
        if (rand() % 3 == 0) { // Randomly decide if a scout detects an intruder
            castle->scouts[i].isIntruder = 1; // Mark as intruder
            printf("%s has detected an intruder!\n", castle->scouts[i].name);
        }
    }
}

void reportStatus(Castle *castle) {
    int intruderCount = 0;

    for (int i = 0; i < SCOUT_SIZE; i++) {
        if (castle->scouts[i].isIntruder) {
            intruderCount++;
        }
    }

    if (intruderCount > 0) {
        printf("ALARM! %d intruder(s) detected!\n", intruderCount);
    } else {
        printf("The Kingdom is safe! No intruders in sight.\n");
    }
}

int main() {
    srand(time(NULL)); // Seed for randomness
    Castle castle;

    initializeCastle(&castle);
    displayScouts(&castle);
    displayEnemies(&castle);

    // Simulate the watch for intruders
    printf("\nScouts are on watch for intruders...\n");
    checkIntruders(&castle);
    
    // Report the status of intruder detection
    printf("\nReporting Status:\n");
    reportStatus(&castle);

    return 0;
}