//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ENEMY_COUNT 5

typedef struct Enemy {
  char name[20];
  int health;
  int attack;
  int defense;
} Enemy;

Enemy enemies[MAX_ENEMY_COUNT];

void initializeEnemies() {
  for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
    enemies[i].name[0] = '\0';
    enemies[i].health = 100;
    enemies[i].attack = rand() % 10 + 1;
    enemies[i].defense = rand() % 10 + 1;
  }
}

void battle(Enemy *enemy) {
  printf("You are facing %s.\n", enemy->name);
  printf("Health: %d, Attack: %d, Defense: %d\n", enemy->health, enemy->attack, enemy->defense);

  int your_attack = rand() % 20 + 1;
  int enemy_defense = rand() % enemy->defense + 1;

  if (your_attack > enemy_defense) {
    enemy->health -= your_attack - enemy_defense;
    printf("You dealt %d damage to %s.\n", your_attack - enemy_defense, enemy->name);
  } else {
    printf("Your attack was blocked by %s.\n", enemy->name);
  }

  if (enemy->health <= 0) {
    printf("You have defeated %s.\n", enemy->name);
  } else {
    printf("Enemy still alive.\n");
  }
}

int main() {
  initializeEnemies();

  for (int i = 0; i < MAX_ENEMY_COUNT; i++) {
    battle(&enemies[i]);
  }

  return 0;
}