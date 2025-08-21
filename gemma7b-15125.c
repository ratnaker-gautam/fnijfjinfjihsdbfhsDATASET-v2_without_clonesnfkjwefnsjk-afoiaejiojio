//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM_CHARACTERS 10

typedef struct Character {
  char name[MAX_NUM_CHARACTERS];
  int health;
  int strength;
  int agility;
  int intelligence;
} Character;

Character createCharacter(char *name, int health, int strength, int agility, int intelligence) {
  Character character;
  strcpy(character.name, name);
  character.health = health;
  character.strength = strength;
  character.agility = agility;
  character.intelligence = intelligence;
  return character;
}

int main() {
  Character hero = createCharacter("Anya", 100, 15, 12, 8);
  Character villain = createCharacter("Malric", 80, 18, 14, 10);

  printf("## The Tale of Anya and Malric\n");

  // Battle sequence
  while (hero.health > 0 && villain.health > 0) {
    // Hero's turn
    int attack_roll = rand() % hero.agility;
    int damage = hero.strength * attack_roll;
    villain.health -= damage;
    printf("%s strikes down %s with a devastating %d damage!\n", hero.name, villain.name, damage);

    // Villain's turn
    attack_roll = rand() % villain.agility;
    damage = villain.strength * attack_roll;
    hero.health -= damage;
    printf("%s strikes down %s with a devastating %d damage!\n", villain.name, hero.name, damage);
  }

  // Hero wins
  if (hero.health > villain.health) {
    printf("Anya has defeated Malric and saved the world!\n");
  }
  // Villain wins
  else if (villain.health > hero.health) {
    printf("Malric has defeated Anya and plunged the world into darkness.\n");
  }
  // Draw
  else {
    printf("Anya and Malric have exhausted their strength, and the battle ends in a draw.\n");
  }

  return 0;
}