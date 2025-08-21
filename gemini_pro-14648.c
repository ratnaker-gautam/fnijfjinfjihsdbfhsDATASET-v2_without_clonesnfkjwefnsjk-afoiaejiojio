//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Constants representing post-apocalyptic resources
#define FOOD 1
#define WATER 2
#define AMMO 3

// Structure representing a survivor
typedef struct {
  int health;
  int resources[3];
  int x;
  int y;
} Survivor;

// Global variables representing the wasteland
int wasteland_size = 10;
int num_survivors = 5;
Survivor survivors[5];

// Function to initialize the wasteland
void init_wasteland() {
  // Initialize the survivors
  for (int i = 0; i < num_survivors; i++) {
    survivors[i].health = 100;
    for (int j = 0; j < 3; j++) {
      survivors[i].resources[j] = rand() % 10;
    }
    survivors[i].x = rand() % wasteland_size;
    survivors[i].y = rand() % wasteland_size;
  }
}

// Function to simulate one turn in the wasteland
void simulate_turn() {
  // Update the survivors' health and resources
  for (int i = 0; i < num_survivors; i++) {
    survivors[i].health--;
    for (int j = 0; j < 3; j++) {
      survivors[i].resources[j]--;
      if (survivors[i].resources[j] < 0) {
        survivors[i].resources[j] = 0;
      }
    }
  }

  // Check for collisions between survivors
  for (int i = 0; i < num_survivors; i++) {
    for (int j = i + 1; j < num_survivors; j++) {
      if (survivors[i].x == survivors[j].x && survivors[i].y == survivors[j].y) {
        // Survivors have collided, resolve the conflict
        int attacker = rand() % 2;
        int defender = 1 - attacker;
        int damage = rand() % 10 + 1;
        survivors[defender].health -= damage;
        if (survivors[defender].health <= 0) {
          // Defender has died, transfer their resources to the attacker
          for (int k = 0; k < 3; k++) {
            survivors[attacker].resources[k] += survivors[defender].resources[k];
          }
        }
      }
    }
  }

  // Move the survivors
  for (int i = 0; i < num_survivors; i++) {
    int direction = rand() % 4;
    switch (direction) {
      case 0:
        survivors[i].x++;
        break;
      case 1:
        survivors[i].x--;
        break;
      case 2:
        survivors[i].y++;
        break;
      case 3:
        survivors[i].y--;
        break;
    }

    // Wrap the survivors around the edges of the wasteland
    if (survivors[i].x < 0) {
      survivors[i].x = wasteland_size - 1;
    } else if (survivors[i].x >= wasteland_size) {
      survivors[i].x = 0;
    }
    if (survivors[i].y < 0) {
      survivors[i].y = wasteland_size - 1;
    } else if (survivors[i].y >= wasteland_size) {
      survivors[i].y = 0;
    }
  }
}

// Function to print the wasteland
void print_wasteland() {
  for (int y = 0; y < wasteland_size; y++) {
    for (int x = 0; x < wasteland_size; x++) {
      // Print the survivor at this location
      int survivor_index = -1;
      for (int i = 0; i < num_survivors; i++) {
        if (survivors[i].x == x && survivors[i].y == y) {
          survivor_index = i;
          break;
        }
      }
      if (survivor_index != -1) {
        printf("S%d", survivor_index);
      } else {
        printf(".");
      }
    }
    printf("\n");
  }
}

int main() {
  // Initialize the wasteland
  init_wasteland();

  // Simulate 100 turns in the wasteland
  for (int i = 0; i < 100; i++) {
    simulate_turn();
  }

  // Print the final state of the wasteland
  print_wasteland();

  return 0;
}