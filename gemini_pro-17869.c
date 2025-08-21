//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int random_range(int min, int max) {
  return rand() % (max - min + 1) + min;
}

// Function to simulate a haunted house
void haunted_house() {
  // Initialize the random number generator
  srand(time(NULL));

  // Create an array of rooms
  char *rooms[] = {"Living room", "Kitchen", "Dining room", "Bedroom", "Bathroom"};

  // Create an array of events
  char *events[] = {"You hear a creaking sound.", "You see a shadow move.", "You feel a cold spot.", "You hear a whisper.", "You see a ghost!"};

  // Loop through the rooms
  for (int i = 0; i < 5; i++) {
    // Print the current room
    printf("You are in the %s.\n", rooms[i]);

    // Generate a random event
    int event = random_range(0, 4);

    // Print the event
    printf("%s\n", events[event]);

    // If the event is "You see a ghost!", end the game
    if (event == 4) {
      printf("You have seen a ghost! You have lost the game.\n");
      return;
    }
  }

  // If the loop completes without seeing a ghost, the player wins
  printf("You have survived the haunted house! You have won the game.\n");
}

int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Play the haunted house game
  haunted_house();

  return 0;
}