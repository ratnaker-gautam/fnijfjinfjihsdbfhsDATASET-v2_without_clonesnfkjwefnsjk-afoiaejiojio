//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 100
#define MAX_EXITS 4

typedef struct room {
  int exits[MAX_EXITS];
  int num_exits;
  int haunted;
} room;

room rooms[MAX_ROOMS];

int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create the rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    // Set the number of exits
    rooms[i].num_exits = rand() % MAX_EXITS + 1;

    // Set the exits
    for (int j = 0; j < rooms[i].num_exits; j++) {
      rooms[i].exits[j] = rand() % MAX_ROOMS;
    }

    // Set the haunted flag
    rooms[i].haunted = rand() % 2;
  }

  // Start the game
  int current_room = 0;
  while (1) {
    // Print the current room
    printf("You are in room %d\n", current_room);

    // Print the exits
    printf("Exits:");
    for (int i = 0; i < rooms[current_room].num_exits; i++) {
      printf(" %d", rooms[current_room].exits[i]);
    }
    printf("\n");

    // Get the user's input
    int next_room;
    printf("Enter the number of the room you want to go to: ");
    scanf("%d", &next_room);

    // Check if the user's input is valid
    if (next_room < 0 || next_room >= MAX_ROOMS) {
      printf("Invalid room number\n");
      continue;
    }

    // Check if the user is trying to go to a room that doesn't exist
    int found = 0;
    for (int i = 0; i < rooms[current_room].num_exits; i++) {
      if (rooms[current_room].exits[i] == next_room) {
        found = 1;
        break;
      }
    }

    if (!found) {
      printf("There is no exit to room %d\n", next_room);
      continue;
    }

    // Move to the next room
    current_room = next_room;

    // Check if the user has won
    if (rooms[current_room].haunted) {
      printf("You have entered a haunted room and lost!\n");
      break;
    }

    // Check if the user has escaped
    if (current_room == 0) {
      printf("You have escaped!\n");
      break;
    }
  }

  return 0;
}