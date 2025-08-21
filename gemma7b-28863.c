//Gemma-7B DATASET v1.0 Category: Haunted House Simulator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 5

typedef struct Ghost {
  char name[20];
  int room;
  int health;
  int attack_power;
} Ghost;

Ghost ghosts[MAX_GHOSTS] = {
  {"Mr. Bartholomew", 1, 100, 20},
  {"Mrs. Jenkins", 2, 80, 15},
  {"Mr. Jenkins", 3, 60, 10},
  {"The Bloody Countess", 4, 40, 5},
  {"The Hungry Ghost", 5, 20, 2}
};

void enter_haunted_house(int room) {
  printf("You have entered room %d.\n", room);

  // Check if there is a ghost in this room
  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].room == room) {
      printf("A ghostly figure has appeared! Prepare for battle!\n");

      // Fight the ghost
      int battle_result = fight_ghost(ghosts[i]);

      // If the ghost is defeated, it will flee the room
      if (battle_result == 1) {
        ghosts[i].room = -1;
        printf("The ghost has fled the room.\n");
      }
    }
  }

  // If there is no ghost in this room, print a message
  if (ghosts[0].room == -1) {
    printf("There is no ghost in this room.\n");
  }
}

int fight_ghost(Ghost ghost) {
  // Attack the ghost
  int damage = attack_ghost(ghost);

  // If the ghost's health is less than or equal to 0, it is defeated
  if (ghost.health - damage <= 0) {
    return 1;
  } else {
    return 0;
  }
}

int attack_ghost(Ghost ghost) {
  // Calculate the amount of damage to deal
  int damage = rand() % ghost.attack_power;

  // Deal the damage
  ghost.health -= damage;

  // Return the amount of damage dealt
  return damage;
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Enter the haunted house
  enter_haunted_house(1);

  return 0;
}