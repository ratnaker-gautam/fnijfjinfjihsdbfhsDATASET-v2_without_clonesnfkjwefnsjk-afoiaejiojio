//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_HEALTH 100
#define MAX_ENEMY_HEALTH 50

typedef struct Character {
  int health;
  int attack;
  char name[20];
} Character;

typedef struct Enemy {
  int health;
  int attack;
  char name[20];
} Enemy;

Character player;
Enemy enemy;

void initialize() {
  player.health = MAX_HEALTH;
  player.attack = 15;
  strcpy(player.name, "Hero");

  enemy.health = MAX_ENEMY_HEALTH;
  enemy.attack = 10;
  strcpy(enemy.name, "Goblin");
}

void battle() {
  while (player.health > 0 && enemy.health > 0) {
    int player_damage = rand() % player.attack + player.attack / 2;
    enemy.health -= player_damage;

    int enemy_damage = rand() % enemy.attack + enemy.attack / 2;
    player.health -= enemy_damage;

    printf("You attacked the %s with %d damage, and it has %d health left.\n", enemy.name, player_damage, enemy.health);
    printf("The %s attacked you with %d damage, and you have %d health left.\n", enemy.name, enemy_damage, player.health);
  }

  if (player.health > enemy.health) {
    printf("You have defeated the %s!\n", enemy.name);
  } else {
    printf("You have been defeated by the %s!\n", enemy.name);
  }
}

int main() {
  initialize();
  battle();

  return 0;
}