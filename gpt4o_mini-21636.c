//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LENGTH 50
#define MAX_COMPANION_LENGTH 100

typedef struct {
    char survivorName[MAX_NAME_LENGTH];
    int age;
    int scavengingSkills; // Scale of 1 to 10
    int combatSkills;     // Scale of 1 to 10
    char companions[MAX_COMPANION_LENGTH];
    int energyLevel;      // Scale of 1 to 100
} Survivor;

Survivor survivors[MAX_RECORDS];
int survivorCount = 0;

void addSurvivor(const char *name, int age, int scavengingSkills, int combatSkills, const char *companions, int energyLevel) {
    if (survivorCount >= MAX_RECORDS) {
        printf("Cannot add more survivors. Max limit reached.\n");
        return;
    }

    strcpy(survivors[survivorCount].survivorName, name);
    survivors[survivorCount].age = age;
    survivors[survivorCount].scavengingSkills = scavengingSkills;
    survivors[survivorCount].combatSkills = combatSkills;
    strcpy(survivors[survivorCount].companions, companions);
    survivors[survivorCount].energyLevel = energyLevel;

    survivorCount++;
}

void displaySurvivors() {
    printf("\nList of Survivors:\n");
    for (int i = 0; i < survivorCount; i++) {
        printf("Name: %s, Age: %d, Scavenging Skills: %d, Combat Skills: %d, Companions: %s, Energy Level: %d\n",
               survivors[i].survivorName, survivors[i].age, survivors[i].scavengingSkills,
               survivors[i].combatSkills, survivors[i].companions, survivors[i].energyLevel);
    }
}

void findBestScavenger() {
    Survivor *bestScavenger = NULL;

    for (int i = 0; i < survivorCount; i++) {
        if (bestScavenger == NULL || survivors[i].scavengingSkills > bestScavenger->scavengingSkills) {
            bestScavenger = &survivors[i];
        }
    }

    if (bestScavenger) {
        printf("\nBest Scavenger: %s with skills: %d\n", bestScavenger->survivorName, bestScavenger->scavengingSkills);
    }
}

void findStrongestSurvivor() {
    Survivor *strongestSurvivor = NULL;

    for (int i = 0; i < survivorCount; i++) {
        if (strongestSurvivor == NULL || survivors[i].combatSkills > strongestSurvivor->combatSkills) {
            strongestSurvivor = &survivors[i];
        }
    }

    if (strongestSurvivor) {
        printf("\nStrongest Survivor: %s with combat skills: %d\n", strongestSurvivor->survivorName, strongestSurvivor->combatSkills);
    }
}

void assessSurvivorEnergy() {
    printf("\nSurvivor Energy Assessment:\n");
    for (int i = 0; i < survivorCount; i++) {
        if (survivors[i].energyLevel < 25) {
            printf("%s is severely fatigued with energy level: %d\n", survivors[i].survivorName, survivors[i].energyLevel);
        } else if (survivors[i].energyLevel < 50) {
            printf("%s is moderately fatigued with energy level: %d\n", survivors[i].survivorName, survivors[i].energyLevel);
        } else {
            printf("%s is fit for survival with energy level: %d\n", survivors[i].survivorName, survivors[i].energyLevel);
        }
    }
}

int main() {
    addSurvivor("Alice", 28, 7, 5, "Bob, Charlie", 60);
    addSurvivor("Bob", 32, 9, 7, "Alice", 45);
    addSurvivor("Charlie", 24, 6, 9, "Alice", 70);
    addSurvivor("David", 45, 8, 4, "Eve", 20);
    addSurvivor("Eve", 30, 5, 6, "David", 80);

    displaySurvivors();
    findBestScavenger();
    findStrongestSurvivor();
    assessSurvivorEnergy();

    return 0;
}