//Gemma-7B DATASET v1.0 Category: System boot optimizer ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TROOPS 100

typedef struct Warrior {
  char name[20];
  int strength;
  int armor;
  int health;
} Warrior;

Warrior warriors[MAX_TROOPS];

void generateWarriors() {
  for (int i = 0; i < MAX_TROOPS; i++) {
    warriors[i].name[0] = 'A' + i;
    warriors[i].strength = rand() % 20 + 10;
    warriors[i].armor = rand() % 5 + 1;
    warriors[i].health = 100;
  }
}

void battle(Warrior *a, Warrior *b) {
  while (a->health > 0 && b->health > 0) {
    int attack = a->strength - b->armor;
    if (attack > 0) {
      b->health -= attack;
    }

    if (b->health <= 0) {
      printf("%s has slain %s!\n", a->name, b->name);
      break;
    }

    attack = b->strength - a->armor;
    if (attack > 0) {
      a->health -= attack;
    }

    if (a->health <= 0) {
      printf("%s has slain %s!\n", b->name, a->name);
      break;
    }
  }

  if (a->health > b->health) {
    printf("%s has won the battle!\n", a->name);
  } else {
    printf("%s has won the battle!\n", b->name);
  }
}

int main() {
  generateWarriors();
  battle(&warriors[0], &warriors[1]);

  return 0;
}