//Gemma-7B DATASET v1.0 Category: Data mining ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct Warrior {
    char name[MAX_SIZE];
    int strength;
    int agility;
    int intelligence;
} Warrior;

int main() {
    // Create an array of warriors
    Warrior warriors[MAX_SIZE] = {
        {"Aragorn", 10, 8, 9},
        {"Frodo Baggins", 8, 9, 7},
        {"Samwise Gamgee", 9, 7, 8},
        {"Gondor", 7, 6, 5},
        {"The White Company", 6, 5, 4}
    };

    // Print the warriors' names
    for (int i = 0; i < MAX_SIZE; i++) {
        printf("%s\n", warriors[i].name);
    }

    // Find the warrior with the highest strength
    Warrior highest_strength = warriors[0];
    for (int i = 1; i < MAX_SIZE; i++) {
        if (warriors[i].strength > highest_strength.strength) {
            highest_strength = warriors[i];
        }
    }

    // Print the warrior with the highest strength
    printf("%s has the highest strength.\n", highest_strength.name);

    // Find the warrior with the highest agility
    Warrior highest_agility = warriors[0];
    for (int i = 1; i < MAX_SIZE; i++) {
        if (warriors[i].agility > highest_agility.agility) {
            highest_agility = warriors[i];
        }
    }

    // Print the warrior with the highest agility
    printf("%s has the highest agility.\n", highest_agility.name);

    // Find the warrior with the highest intelligence
    Warrior highest_intelligence = warriors[0];
    for (int i = 1; i < MAX_SIZE; i++) {
        if (warriors[i].intelligence > highest_intelligence.intelligence) {
            highest_intelligence = warriors[i];
        }
    }

    // Print the warrior with the highest intelligence
    printf("%s has the highest intelligence.\n", highest_intelligence.name);

    return 0;
}