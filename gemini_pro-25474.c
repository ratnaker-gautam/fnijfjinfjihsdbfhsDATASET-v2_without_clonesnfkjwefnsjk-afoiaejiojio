//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: surrealist
#include <stdio.h>
#include <time.h>

int main() {
  // Seed the random number generator with the current time
  srand(time(NULL));

  // Create an array of surrealist room descriptions
  char *rooms[] = {
    "A vast, empty room with a single door in the center.",
    "A room filled with floating eyeballs that watch your every move.",
    "A room with a floor made of water and a ceiling made of fire.",
    "A room with a table set for a banquet, but the food is all rotten.",
    "A room with a bookcase filled with books that are all blank.",
    "A room with a mirror that shows you your future, but it's always changing.",
    "A room with a window that looks out onto a world that is both beautiful and terrifying.",
    "A room with a door that leads to another dimension.",
    "A room with a staircase that leads to nowhere.",
    "A room with a secret passage that leads to a hidden treasure."
  };

  // Create a function to generate a random room description
  char *get_random_room() {
    return rooms[rand() % 10];
  }

  // Create a function to simulate walking through a haunted house
  void walk_through_haunted_house() {
    // Start in the first room
    char *current_room = get_random_room();

    // Loop until the user exits the haunted house
    while (current_room != NULL) {
      // Print the current room description
      printf("%s\n", current_room);

      // Get the user's input
      char input[100];
      printf("> ");
      scanf("%s", input);

      // Check if the user wants to exit the haunted house
      if (strcmp(input, "exit") == 0) {
        current_room = NULL;
      } else {
        // Get the next room description
        current_room = get_random_room();
      }
    }
  }

  // Start the haunted house simulation
  walk_through_haunted_house();

  return 0;
}