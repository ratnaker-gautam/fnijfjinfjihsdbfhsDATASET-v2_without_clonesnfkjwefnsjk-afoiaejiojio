//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Declare the possible events
#define NUM_EVENTS 5
char *events[] = {
  "You hear a creaking sound.",
  "You see a shadow move.",
  "You feel a cold spot.",
  "You smell something rotten.",
  "You hear a scream."
};

// Declare the possible rooms
#define NUM_ROOMS 5
char *rooms[] = {
  "The living room",
  "The kitchen",
  "The bedroom",
  "The bathroom",
  "The attic"
};

// Declare the player's state
struct player {
  int health;
  int sanity;
};

// Initialize the player's state
struct player player = {
  .health = 100,
  .sanity = 100
};

// Print the player's state
void print_player_state() {
  printf("Health: %d\n", player.health);
  printf("Sanity: %d\n", player.sanity);
  printf("\n");
}

// Generate a random event
char *generate_event() {
  return events[rand() % NUM_EVENTS];
}

// Generate a random room
char *generate_room() {
  return rooms[rand() % NUM_ROOMS];
}

// Handle an event
void handle_event(char *event) {
  // Print the event
  printf("%s\n", event);

  // Decrease the player's health or sanity
  if (strcmp(event, "You hear a scream.") == 0) {
    player.sanity -= 10;
  } else {
    player.health -= 5;
  }

  // Check if the player has died
  if (player.health <= 0 || player.sanity <= 0) {
    printf("You have died!\n");
    exit(0);
  }
}

// Main game loop
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Print the player's initial state
  print_player_state();

  // Loop until the player has died
  while (player.health > 0 && player.sanity > 0) {
    // Generate a random event
    char *event = generate_event();

    // Generate a random room
    char *room = generate_room();

    // Print the room and the event
    printf("You are in %s.\n", room);
    handle_event(event);

    // Print the player's state
    print_player_state();
  }

  return 0;
}