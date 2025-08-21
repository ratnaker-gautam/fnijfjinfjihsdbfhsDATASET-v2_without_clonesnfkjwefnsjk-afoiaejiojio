//Gemma-7B DATASET v1.0 Category: Math exercise ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_ELVES 10

typedef struct Elf {
    char name[20];
    int strength;
    int agility;
    int wisdom;
} Elf;

Elf elves[MAX_ELVES];

void create_elves() {
    for (int i = 0; i < MAX_ELVES; i++) {
        elves[i].name[0] = '\0';
        elves[i].strength = 0;
        elves[i].agility = 0;
        elves[i].wisdom = 0;
    }
}

void battle(Elf *elf1, Elf *elf2) {
    int damage = 0;

    if (elf1->strength > elf2->agility) {
        damage = elf1->strength - elf2->agility;
    } else {
        damage = elf2->agility - elf1->strength;
    }

    printf("%s dealt %d damage to %s.\n", elf1->name, damage, elf2->name);
}

int main() {
    create_elves();

    Elf elf1;
    strcpy(elf1.name, "Thorin");
    elf1.strength = 15;
    elf1.agility = 12;
    elf1.wisdom = 13;

    Elf elf2;
    strcpy(elf2.name, "Legolas");
    elf2.strength = 12;
    elf2.agility = 14;
    elf2.wisdom = 11;

    battle(&elf1, &elf2);

    return 0;
}