//GEMINI-pro DATASET v1.0 Category: Automated Fortune Teller ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

enum {
  WEAPON_SWORD,
  WEAPON_AXE,
  WEAPON_MACE,
  WEAPON_DAGGER,
  WEAPON_BOW,
  WEAPON_STAFF,
  WEAPON_WAND,
  NUM_WEAPONS
};

const char *weapon_names[] = {
  "Sword", "Axe", "Mace", "Dagger", "Bow", "Staff", "Wand"
};

enum {
  ARMOR_LEATHER,
  ARMOR_CHAIN,
  ARMOR_PLATE,
  NUM_ARMORS
};

const char *armor_names[] = {
  "Leather", "Chain", "Plate"
};

enum {
  POTION_HEALTH,
  POTION_MANA,
  POTION_STAMINA,
  NUM_POTIONS
};

const char *potion_names[] = {
  "Health Potion", "Mana Potion", "Stamina Potion"
};

enum {
  ARTIFACT_CLOAK,
  ARTIFACT_RING,
  ARTIFACT_AMULET,
  NUM_ARTIFACTS
};

const char *artifact_names[] = {
  "Cloak of Protection", "Ring of Power", "Amulet of Wisdom"
};

typedef struct {
  int weapon;
  int armor;
  int potion;
  int artifact;
} player_t;

void generate_player(player_t *player) {
  srand(time(NULL));

  player->weapon = rand() % NUM_WEAPONS;
  player->armor = rand() % NUM_ARMORS;
  player->potion = rand() % NUM_POTIONS;
  player->artifact = rand() % NUM_ARTIFACTS;
}

void print_player(const player_t *player) {
  printf("Your fortune is:\n");
  printf("  Weapon: %s\n", weapon_names[player->weapon]);
  printf("  Armor: %s\n", armor_names[player->armor]);
  printf("  Potion: %s\n", potion_names[player->potion]);
  printf("  Artifact: %s\n", artifact_names[player->artifact]);
}

int main() {
  player_t player;
  generate_player(&player);
  print_player(&player);

  return 0;
}