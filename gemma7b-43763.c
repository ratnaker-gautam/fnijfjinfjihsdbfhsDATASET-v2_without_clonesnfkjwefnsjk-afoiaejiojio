//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20

typedef struct Warrior {
  char name[MAX_NAME_LENGTH];
  int health;
  int strength;
  int armor;
  int experience;
  int level;
} Warrior;

void battle(Warrior *warrior1, Warrior *warrior2) {
  int damage1 = warrior1->strength - warrior2->armor;
  int damage2 = warrior2->strength - warrior1->armor;

  if (damage1 > damage2) {
    warrior2->health -= damage1;
  } else {
    warrior1->health -= damage2;
  }

  if (warrior1->health <= 0) {
    printf("%s has been slain!", warrior1->name);
  } else if (warrior2->health <= 0) {
    printf("%s has been slain!", warrior2->name);
  }
}

int main() {
  Warrior warrior1;
  Warrior warrior2;

  strcpy(warrior1.name, "Sir Aric");
  warrior1.health = 100;
  warrior1.strength = 15;
  warrior1.armor = 5;
  warrior1.experience = 0;
  warrior1.level = 1;

  strcpy(warrior2.name, "The Dragon");
  warrior2.health = 80;
  warrior2.strength = 12;
  warrior2.armor = 2;
  warrior2.experience = 0;
  warrior2.level = 1;

  battle(&warrior1, &warrior2);

  return 0;
}