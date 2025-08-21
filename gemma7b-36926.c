//Gemma-7B DATASET v1.0 Category: Terminal Based Game ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PLAYER_HEALTH 100
#define MAX_ENEMY_HEALTH 50

typedef struct Character {
  char name[20];
  int health;
  int attack;
  int defense;
} Character;

Character player;
Character enemy;

void initializeCharacters() {
  strcpy(player.name, "The Hero");
  player.health = MAX_PLAYER_HEALTH;
  player.attack = 20;
  player.defense = 15;

  strcpy(enemy.name, "The Evil Overlord");
  enemy.health = MAX_ENEMY_HEALTH;
  enemy.attack = 18;
  enemy.defense = 12;
}

void battle() {
  int playerTurn = 1;

  while (player.health > 0 && enemy.health > 0) {
    if (playerTurn) {
      int damage = player.attack - enemy.defense;
      enemy.health -= damage;

      printf("%s attacks %s for %d damage!\n", player.name, enemy.name, damage);
    } else {
      int damage = enemy.attack - player.defense;
      player.health -= damage;

      printf("%s attacks %s for %d damage!\n", enemy.name, player.name, damage);
    }

    playerTurn = !playerTurn;
  }

  if (player.health > enemy.health) {
    printf("%s has defeated %s!\n", player.name, enemy.name);
  } else {
    printf("%s has been defeated by %s.\n", enemy.name, player.name);
  }
}

int main() {
  initializeCharacters();
  battle();

  return 0;
}