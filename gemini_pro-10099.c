//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: post-apocalyptic
// Amidst the desolate ruins, where chaos reigned supreme,
// a lone survivor emerged, his mind a fortress of logic.

#include <stdio.h>
#include <stdlib.h>

// Bartering in a world where chaos ruled, required a keen eye for value
int barter(int supplies, int ammo) {
  return (supplies * 2) + (ammo * 5);
}

// Hunger gnawed at their bellies, sustenance was their only solace
int gather_rations(int scavengers, int days) {
  return scavengers * days * 10;
}

// Ammunition, the lifeblood of survival, a precious commodity
int scavenge_ammo(int abandoned_caches, int rounds_per_cache) {
  return abandoned_caches * rounds_per_cache;
}

// Unity offered strength, a beacon of hope amidst the desolation
int form_alliance(int tribes, int warriors_per_tribe) {
  return tribes * warriors_per_tribe;
}

// The ultimate quest, reclaiming their shattered world
int reclaim_civilization(int alliances, int resources) {
  return alliances * resources * 100;
}

// A glimpse into the shattered world, where hope flickered amidst despair
int main() {
  int supplies = 50; // Scavenged supplies to sustain life
  int ammo = 20; // Bullets, the currency of survival
  int scavengers = 10; // Desperate souls seeking sustenance
  int days = 3; // Time was a relentless enemy
  int abandoned_caches = 5; // Relics of a forgotten past
  int rounds_per_cache = 50; // Bullets, the key to survival
  int tribes = 3; // Scattered remnants of humanity
  int warriors_per_tribe = 20; // Strength in unity
  int alliances = 2; // A glimmer of hope in a darkened world
  int resources = 100; // Building blocks for a new beginning

  int scavenged_rations = gather_rations(scavengers, days); // Food for the weary
  int scavenged_ammo = scavenge_ammo(abandoned_caches, rounds_per_cache); // Bullets for the battle
  int bartered_value = barter(supplies, ammo); // Trading for survival
  int formed_alliance = form_alliance(tribes, warriors_per_tribe); // Unity against the odds
  int reclaimed_civilization = reclaim_civilization(alliances, resources); // The distant dream of a restored world

  // Echoes of civilization amidst the ruins, a testament to resilience
  printf("In the ashes of despair, we scavenged rations: %d\n", scavenged_rations);
  printf("Through perilous quests, we gathered ammo: %d\n", scavenged_ammo);
  printf("Bartering kept us alive, its value: %d\n", bartered_value);
  printf("Together we stood strong, our alliance forged: %d\n", formed_alliance);
  printf("With resilience as our guide, we reclaimed civilization: %d\n", reclaimed_civilization);

  return 0; // A flicker of hope in a crumbling world
}