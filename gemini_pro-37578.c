//GEMINI-pro DATASET v1.0 Category: Game ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH + 1];
    int health;
    int attack;
    int defense;
} Character;

typedef struct {
    Character* characters;
    int numCharacters;
} Party;

void createCharacter(Character* character, const char* name, int health, int attack, int defense) {
    strncpy(character->name, name, MAX_NAME_LENGTH);
    character->health = health;
    character->attack = attack;
    character->defense = defense;
}

void createParty(Party* party, Character* characters, int numCharacters) {
    party->characters = characters;
    party->numCharacters = numCharacters;
}

void printCharacter(const Character* character) {
    printf("Name: %s\n", character->name);
    printf("Health: %d\n", character->health);
    printf("Attack: %d\n", character->attack);
    printf("Defense: %d\n", character->defense);
}

void printParty(const Party* party) {
    for (int i = 0; i < party->numCharacters; i++) {
        printCharacter(&party->characters[i]);
        printf("\n");
    }
}

int main() {
    Character characters[3];
    createCharacter(&characters[0], "Warrior", 100, 10, 5);
    createCharacter(&characters[1], "Mage", 50, 15, 2);
    createCharacter(&characters[2], "Healer", 75, 5, 10);

    Party party;
    createParty(&party, characters, 3);

    printParty(&party);

    return 0;
}