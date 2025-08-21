//Gemma-7B DATASET v1.0 Category: Table Game ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUMBER_OF_TROOPS 10

typedef struct troop {
    char name[20];
    int strength;
    int health;
} troop;

void battle(troop *a, troop *b) {
    int a_strength = a->strength;
    int b_strength = b->strength;
    int a_health = a->health;
    int b_health = b->health;

    while (a_health > 0 && b_health > 0) {
        int damage = rand() % (a_strength - b_strength + 1) + b_strength;
        a_health -= damage;
        printf("%s has dealt %d damage to %s.\n", a->name, damage, b->name);

        damage = rand() % (b_strength - a_strength + 1) + a_strength;
        b_health -= damage;
        printf("%s has dealt %d damage to %s.\n", b->name, damage, a->name);
    }

    if (a_health <= 0) {
        printf("%s has been defeated.\n", a->name);
    } else if (b_health <= 0) {
        printf("%s has been defeated.\n", b->name);
    } else {
        printf("It is a draw.\n");
    }
}

int main() {
    troop a;
    a.name[0] = 'A';
    a.strength = 8;
    a.health = 100;

    troop b;
    b.name[0] = 'B';
    b.strength = 6;
    b.health = 80;

    battle(&a, &b);

    return 0;
}