//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMIES 10

typedef struct Enemy {
  char name[20];
  int health;
  int attack;
  int defense;
} Enemy;

Enemy enemies[MAX_ENEMIES];

void initializeEnemies() {
  for (int i = 0; i < MAX_ENEMIES; i++) {
    enemies[i].name[0] = '\0';
    enemies[i].health = 100;
    enemies[i].attack = rand() % 20 + 1;
    enemies[i].defense = rand() % 20 + 1;
  }
}

int main() {
  initializeEnemies();

  // Create a random encounter
  int encounter = rand() % MAX_ENEMIES;

  // Engage in battle
  printf("You encounter %s!\n", enemies[encounter].name);
  printf("Health: %d\n", enemies[encounter].health);

  // Attack and defend
  int attack_roll = rand() % 20 + 1;
  int defense_roll = enemies[encounter].defense;

  // Check if the attack is successful
  if (attack_roll > defense_roll) {
    enemies[encounter].health -= attack_roll - defense_roll;
    printf("Your attack was successful!\n");
  } else {
    printf("Your attack was unsuccessful.\n");
  }

  // Check if the enemy is still alive
  if (enemies[encounter].health > 0) {
    printf("The enemy is still alive.\n");
  } else {
    printf("You have defeated %s!\n", enemies[encounter].name);
  }

  return 0;
}