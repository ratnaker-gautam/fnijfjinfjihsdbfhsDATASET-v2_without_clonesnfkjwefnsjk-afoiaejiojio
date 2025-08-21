//Falcon-180B DATASET v1.0 Category: Dice Roller ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIDES 1000
#define MAX_DICE 100

typedef struct {
    int numSides;
    char *name;
} Die;

typedef struct {
    Die *dice;
    int numDice;
} Roll;

void initDice(Die *dice, int numDice) {
    for (int i = 0; i < numDice; i++) {
        dice[i].numSides = 0;
        dice[i].name = NULL;
    }
}

void addDie(Die *dice, int numDice, int numSides, char *name) {
    if (numDice >= MAX_DICE) {
        printf("Error: Too many dice.\n");
        exit(1);
    }
    if (numSides <= 0 || numSides > MAX_SIDES) {
        printf("Error: Invalid number of sides.\n");
        exit(1);
    }
    for (int i = 0; i < numDice; i++) {
        if (dice[i].name == NULL) {
            dice[i].numSides = numSides;
            dice[i].name = name;
            return;
        }
    }
    printf("Error: Duplicate die name.\n");
    exit(1);
}

int rollDice(Roll *roll) {
    srand(time(NULL));
    int total = 0;
    for (int i = 0; i < roll->numDice; i++) {
        int rollValue = rand() % roll->dice[i].numSides + 1;
        printf("%s: %d\n", roll->dice[i].name, rollValue);
        total += rollValue;
    }
    return total;
}

int main() {
    Die dice[MAX_DICE];
    Roll roll;
    initDice(dice, 0);
    addDie(dice, 0, 6, "D6");
    addDie(dice, 0, 8, "D8");
    addDie(dice, 0, 10, "D10");
    addDie(dice, 0, 12, "D12");
    addDie(dice, 0, 20, "D20");
    roll.dice = dice;
    roll.numDice = 5;
    int total = rollDice(&roll);
    printf("Total: %d\n", total);
    return 0;
}