//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: beginner-friendly
/*
 * Haunted House Simulator
 *
 * A beginner-friendly C program to simulate a haunted house
 *
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_GHOSTS 10
#define MAX_ROOMS 10
#define MAX_OBSTACLES 10

// Structure to represent a room
struct room {
  int id;
  int ghost_id;
  int obstacles[MAX_OBSTACLES];
};

// Structure to represent a ghost
struct ghost {
  int id;
  int room_id;
  int obstacle_id;
  int haunt_timer;
};

// Array of rooms
struct room rooms[MAX_ROOMS];

// Array of ghosts
struct ghost ghosts[MAX_GHOSTS];

// Array of obstacles
int obstacles[MAX_OBSTACLES];

// Function to generate a random number between min and max
int random_num(int min, int max) {
  return min + (rand() % (max - min + 1));
}

// Function to initialize the game
void init_game() {
  // Initialize the rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].id = i;
    rooms[i].ghost_id = -1;
  }

  // Initialize the ghosts
  for (int i = 0; i < MAX_GHOSTS; i++) {
    ghosts[i].id = i;
    ghosts[i].room_id = -1;
    ghosts[i].obstacle_id = -1;
    ghosts[i].haunt_timer = 0;
  }

  // Initialize the obstacles
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    obstacles[i] = random_num(0, MAX_ROOMS - 1);
  }
}

// Function to update the game state
void update_game() {
  // Update the ghosts
  for (int i = 0; i < MAX_GHOSTS; i++) {
    if (ghosts[i].room_id != -1) {
      // Decrement the haunt timer for the ghost
      ghosts[i].haunt_timer--;

      // If the haunt timer is 0, move the ghost to a new room
      if (ghosts[i].haunt_timer == 0) {
        ghosts[i].room_id = random_num(0, MAX_ROOMS - 1);
        ghosts[i].obstacle_id = random_num(0, MAX_OBSTACLES - 1);
        ghosts[i].haunt_timer = random_num(10, 20);
      }
    }
  }
}

// Function to display the game state
void display_game() {
  // Display the rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    printf("Room %d: ", rooms[i].id);
    if (rooms[i].ghost_id != -1) {
      printf("Ghost %d\n", ghosts[rooms[i].ghost_id].id);
    } else {
      printf("Empty\n");
    }
  }

  // Display the ghosts
  for (int i = 0; i < MAX_GHOSTS; i++) {
    printf("Ghost %d: ", ghosts[i].id);
    if (ghosts[i].room_id != -1) {
      printf("Room %d, Obstacle %d, Haunt timer %d\n", rooms[ghosts[i].room_id].id, obstacles[ghosts[i].obstacle_id], ghosts[i].haunt_timer);
    } else {
      printf("Free\n");
    }
  }

  // Display the obstacles
  for (int i = 0; i < MAX_OBSTACLES; i++) {
    printf("Obstacle %d: Room %d\n", obstacles[i], rooms[obstacles[i]].id);
  }
}

int main() {
  srand(time(NULL));

  // Initialize the game
  init_game();

  // Play the game
  while (1) {
    // Update the game state
    update_game();

    // Display the game state
    display_game();

    // Wait for input
    printf("Press enter to continue...\n");
    getchar();
  }

  return 0;
}