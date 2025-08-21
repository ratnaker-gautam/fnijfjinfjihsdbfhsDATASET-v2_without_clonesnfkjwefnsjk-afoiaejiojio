//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of rooms in the haunted house
#define NUM_ROOMS 10

// Define the different types of rooms
#define ROOM_TYPE_EMPTY 0
#define ROOM_TYPE_SPOOKY 1
#define ROOM_TYPE_SCARY 2
#define ROOM_TYPE_DEATH 3

// Define the different types of events
#define EVENT_TYPE_NONE 0
#define EVENT_TYPE_CREAK 1
#define EVENT_TYPE_GROAN 2
#define EVENT_TYPE_SCREAM 3
#define EVENT_TYPE_DEATH 4

// Define the structure of a room
typedef struct {
  int type;
  int event;
} room_t;

// Define the structure of the haunted house
typedef struct {
  room_t rooms[NUM_ROOMS];
} haunted_house_t;

// Initialize the haunted house
void init_haunted_house(haunted_house_t *haunted_house) {
  // Seed the random number generator
  srand(time(NULL));

  // Set the type of each room
  for (int i = 0; i < NUM_ROOMS; i++) {
    haunted_house->rooms[i].type = rand() % 4;
  }

  // Set the event of each room
  for (int i = 0; i < NUM_ROOMS; i++) {
    if (haunted_house->rooms[i].type == ROOM_TYPE_EMPTY) {
      haunted_house->rooms[i].event = EVENT_TYPE_NONE;
    } else {
      haunted_house->rooms[i].event = rand() % 4 + 1;
    }
  }
}

// Print the haunted house
void print_haunted_house(haunted_house_t *haunted_house) {
  for (int i = 0; i < NUM_ROOMS; i++) {
    printf("Room %d: ", i + 1);
    switch (haunted_house->rooms[i].type) {
      case ROOM_TYPE_EMPTY:
        printf("Empty");
        break;
      case ROOM_TYPE_SPOOKY:
        printf("Spooky");
        break;
      case ROOM_TYPE_SCARY:
        printf("Scary");
        break;
      case ROOM_TYPE_DEATH:
        printf("Death");
        break;
    }
    printf("\n");

    switch (haunted_house->rooms[i].event) {
      case EVENT_TYPE_NONE:
        printf("No event");
        break;
      case EVENT_TYPE_CREAK:
        printf("Creak");
        break;
      case EVENT_TYPE_GROAN:
        printf("Groan");
        break;
      case EVENT_TYPE_SCREAM:
        printf("Scream");
        break;
      case EVENT_TYPE_DEATH:
        printf("Death");
        break;
    }
    printf("\n\n");
  }
}

// Simulate the haunted house
void simulate_haunted_house(haunted_house_t *haunted_house) {
  // Get the current room
  int current_room = 0;

  // Loop until the player dies or escapes
  while (current_room != NUM_ROOMS - 1 && haunted_house->rooms[current_room].event != EVENT_TYPE_DEATH) {
    // Print the current room
    print_haunted_house(haunted_house);

    // Get the player's input
    printf("What do you want to do? (n/s/e/w/q): ");
    char input = getchar();

    // Move the player
    switch (input) {
      case 'n':
        if (current_room > 0) {
          current_room--;
        }
        break;
      case 's':
        if (current_room < NUM_ROOMS - 1) {
          current_room++;
        }
        break;
      case 'e':
        if (current_room % 2 == 0) {
          current_room++;
        }
        break;
      case 'w':
        if (current_room % 2 == 1) {
          current_room--;
        }
        break;
      case 'q':
        exit(0);
        break;
    }

    // Trigger the event in the current room
    switch (haunted_house->rooms[current_room].event) {
      case EVENT_TYPE_CREAK:
        printf("You hear a creak.\n");
        break;
      case EVENT_TYPE_GROAN:
        printf("You hear a groan.\n");
        break;
      case EVENT_TYPE_SCREAM:
        printf("You hear a scream.\n");
        break;
      case EVENT_TYPE_DEATH:
        printf("You are dead.\n");
        exit(0);
        break;
    }
  }

  // Print the ending message
  if (current_room == NUM_ROOMS - 1) {
    printf("Congratulations! You escaped the haunted house.\n");
  } else {
    printf("You died in the haunted house.\n");
  }
}

int main() {
  // Initialize the haunted house
  haunted_house_t haunted_house;
  init_haunted_house(&haunted_house);

  // Simulate the haunted house
  simulate_haunted_house(&haunted_house);

  return 0;
}