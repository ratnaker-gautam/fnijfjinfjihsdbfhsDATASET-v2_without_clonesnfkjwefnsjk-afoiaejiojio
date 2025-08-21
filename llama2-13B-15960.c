//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CASTLE_HEIGHT 20
#define CASTLE_WIDTH 30

struct castle {
    char name[20];
    int health;
    int gold;
};

void knight_attack(struct castle *castle) {
    if (castle->health <= 0) {
        printf("Thy castle hath fallen! Thou hast been defeated by the mighty knight!\n");
        exit(1);
    }

    printf("The knight chargeth forth with great ferocity, dealing %d points of damage to the castle's walls!\n", castle->health - 5);
    castle->health -= 5;
}

void dragon_breath(struct castle *castle) {
    if (castle->health <= 0) {
        printf("The castle hath been reduced to ruins by the dragon's fiery breath! Thou hast been defeated by the mighty dragon!\n");
        exit(1);
    }

    printf("The dragon unleasheth a stream of fire, dealing %d points of damage to the castle's walls!\n", castle->health - 10);
    castle->health -= 10;
}

void peasant_reinforce(struct castle *castle) {
    castle->health += 5;
    printf("The peasants hath reinforced the castle's walls, restoring %d points of health!\n", castle->health);
}

int main() {
    struct castle castle;

    // Initialize castle
    strcpy(castle.name, "Kingdom of the Brave");
    castle.health = CASTLE_HEIGHT * CASTLE_WIDTH;
    castle.gold = 1000;

    // Knight attack
    knight_attack(&castle);

    // Dragon breath
    dragon_breath(&castle);

    // Peasant reinforce
    peasant_reinforce(&castle);

    return 0;
}