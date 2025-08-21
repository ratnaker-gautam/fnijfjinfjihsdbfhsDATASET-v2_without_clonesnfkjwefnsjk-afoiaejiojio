//Gemma-7B DATASET v1.0 Category: Procedural Space Adventure ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ENEMY_COUNT 10
#define MAX_ITEM_COUNT 20

typedef struct SpaceShip {
  char name[20];
  int health;
  int armor;
  int weapons[3];
  int ammo[3];
} SpaceShip;

typedef struct Enemy {
  char name[20];
  int health;
  int armor;
  int weapons[3];
  int ammo[3];
} Enemy;

typedef struct Item {
  char name[20];
  int value;
  int quantity;
} Item;

void generate_space_ship(SpaceShip *ship) {
  ship->health = rand() % 100 + 100;
  ship->armor = rand() % 20 + 10;
  ship->weapons[0] = rand() % 3 + 1;
  ship->weapons[1] = rand() % 3 + 1;
  ship->weapons[2] = rand() % 3 + 1;
  ship->ammo[0] = rand() % 20 + 1;
  ship->ammo[1] = rand() % 20 + 1;
  ship->ammo[2] = rand() % 20 + 1;
  ship->name[0] = 'A' + rand() % 26;
}

void generate_enemy(Enemy *enemy) {
  enemy->health = rand() % 100 + 100;
  enemy->armor = rand() % 20 + 10;
  enemy->weapons[0] = rand() % 3 + 1;
  enemy->weapons[1] = rand() % 3 + 1;
  enemy->weapons[2] = rand() % 3 + 1;
  enemy->ammo[0] = rand() % 20 + 1;
  enemy->ammo[1] = rand() % 20 + 1;
  enemy->ammo[2] = rand() % 20 + 1;
  enemy->name[0] = 'A' + rand() % 26;
}

void generate_item(Item *item) {
  item->name[0] = 'I' + rand() % 26;
  item->value = rand() % 10 + 1;
  item->quantity = rand() % 20 + 1;
}

int main() {
  SpaceShip ship;
  generate_space_ship(&ship);

  Enemy enemy;
  generate_enemy(&enemy);

  Item item;
  generate_item(&item);

  printf("Space Ship Name: %s\n", ship.name);
  printf("Health: %d\n", ship.health);
  printf("Armor: %d\n", ship.armor);
  printf("Weapons:**\n");
  for (int i = 0; i < 3; i++) {
    printf("%s: %d ammo\n", ship.weapons[i], ship.ammo[i]);
  }

  printf("Enemy Name: %s\n", enemy.name);
  printf("Health: %d\n", enemy.health);
  printf("Armor: %d\n", enemy.armor);
  printf("Weapons:**\n");
  for (int i = 0; i < 3; i++) {
    printf("%s: %d ammo\n", enemy.weapons[i], enemy.ammo[i]);
  }

  printf("Item Name: %s\n", item.name);
  printf("Value: %d\n", item.value);
  printf("Quantity: %d\n", item.quantity);

  return 0;
}