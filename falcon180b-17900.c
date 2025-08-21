//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_DICE 1000

typedef struct {
    int numDice;
    int numSides;
    int rollResult[MAX_DICE];
} RollData;

void initDice(RollData *rollData) {
    rollData->numDice = 0;
    rollData->numSides = 0;
    for (int i = 0; i < MAX_DICE; i++) {
        rollData->rollResult[i] = 0;
    }
}

void addDice(RollData *rollData) {
    rollData->numDice++;
}

void setNumSides(RollData *rollData, int numSides) {
    rollData->numSides = numSides;
}

void rollDice(RollData *rollData) {
    srand(time(NULL));
    for (int i = 0; i < rollData->numDice; i++) {
        rollData->rollResult[i] = rand() % rollData->numSides + 1;
    }
}

void printDice(RollData *rollData) {
    printf("Rolling %d dice with %d sides:\n", rollData->numDice, rollData->numSides);
    for (int i = 0; i < rollData->numDice; i++) {
        printf("Dice %d: %d\n", i+1, rollData->rollResult[i]);
    }
}

int main() {
    RollData rollData;
    initDice(&rollData);
    addDice(&rollData);
    setNumSides(&rollData, 6);
    rollDice(&rollData);
    printDice(&rollData);
    return 0;
}