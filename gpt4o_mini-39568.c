//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to simulate a post-apocalyptic environment
// Here we represent structures of survivors as bitmasks, denoting their traits
typedef struct {
    unsigned char isSurvivor : 1; // 1-bit: Is the entity a survivor?
    unsigned char hasSupplies : 1; // 1-bit: Does the entity have supplies?
    unsigned char knowsCombat : 1; // 1-bit: Is the entity trained in combat?
    unsigned char isInfected : 1; // 1-bit: Is the entity infected?
} SurvivorTraits;

// Function prototypes
void printTraits(unsigned char traitMask);
void initializeSurvivors(SurvivorTraits* survivors, int count);
void assessSurvivors(SurvivorTraits* survivors, int count);
void fightComparison(SurvivorTraits a, SurvivorTraits b);

int main() {
    srand(time(NULL)); // Initialize random number generator

    const int NUM_SURVIVORS = 10;
    SurvivorTraits survivors[NUM_SURVIVORS];

    initializeSurvivors(survivors, NUM_SURVIVORS);
    assessSurvivors(survivors, NUM_SURVIVORS);

    return 0;
}

void initializeSurvivors(SurvivorTraits* survivors, int count) {
    for (int i = 0; i < count; i++) {
        survivors[i].isSurvivor = rand() % 2;
        survivors[i].hasSupplies = rand() % 2;
        survivors[i].knowsCombat = rand() % 2;
        survivors[i].isInfected = rand() % 2;

        printf("Survivor %d initialized: ", i + 1);
        printTraits(*(unsigned char*)&survivors[i]);
    }
}

void printTraits(unsigned char traitMask) {
    printf("Traits Mask: %02X | ", traitMask);
    printf("Survivor: %s | Supplies: %s | Combat: %s | Infected: %s\n",
        (traitMask & 0x1) ? "Yes" : "No", 
        (traitMask & 0x2) ? "Yes" : "No", 
        (traitMask & 0x4) ? "Yes" : "No", 
        (traitMask & 0x8) ? "Yes" : "No");
}

void assessSurvivors(SurvivorTraits* survivors, int count) {
    printf("\nAssessing Survivors:\n");

    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            printf("Comparing Survivor %d and Survivor %d:\n", i + 1, j + 1);
            fightComparison(survivors[i], survivors[j]);
        }
    }
}

void fightComparison(SurvivorTraits a, SurvivorTraits b) {
    unsigned char aMask = *(unsigned char*)&a;
    unsigned char bMask = *(unsigned char*)&b;

    // Manage combat scenarios based on traits
    if ((aMask & 0x1) && (bMask & 0x1)) { // Both are survivors
        if ((aMask & 0x4) && !(bMask & 0x4)) { // a knows combat, b does not
            printf("Survivor A wins!\n");
        } else if (!(aMask & 0x4) && (bMask & 0x4)) { // b knows combat, a does not
            printf("Survivor B wins!\n");
        } else {
            printf("It's a stalemate!\n");
        }
    } else if (!(aMask & 0x1) && !(bMask & 0x1)) {
        printf("Both failed as survivors, no combat happens.\n");
    } else {
        if (aMask & 0x1) {
            printf("Survivor A wins by default!\n");
        } else {
            printf("Survivor B wins by default!\n");
        }
    }
    
    // If one of them is infected, they lose immediately.
    if ((aMask & 0x8) && (bMask & 0x8)) {
        printf("Both are infected, both fall!\n");
    } else if (aMask & 0x8) {
        printf("Survivor A is infected and loses!\n");
    } else if (bMask & 0x8) {
        printf("Survivor B is infected and loses!\n");
    }
}