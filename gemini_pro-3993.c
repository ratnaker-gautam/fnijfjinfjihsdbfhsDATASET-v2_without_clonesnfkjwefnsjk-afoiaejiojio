//GEMINI-pro DATASET v1.0 Category: Haunted House Simulator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

// Haunted House Simulator constants
#define NUM_ROOMS 6
#define MAX_EVENTS 10
#define MAX_EVENT_DESCRIPTIONS 100
#define MAX_EVENT_DESCRIPTIONS_LENGTH 100

// Haunted House Simulator data structures
typedef struct {
  char *description;
  int probability;
} Event;

typedef struct {
  char *name;
  Event *events[MAX_EVENTS];
  int num_events;
} Room;

// Haunted House Simulator global variables
Room rooms[NUM_ROOMS];
Event events[MAX_EVENT_DESCRIPTIONS];
int num_events;

// Haunted House Simulator prototypes
void init_events();
void init_rooms();
void print_room(Room *room);
void print_events(Room *room);
void simulate_haunted_house();

// Haunted House Simulator main function
int main() {
  // Initialize the random number generator
  srand(time(NULL));

  // Initialize the events
  init_events();

  // Initialize the rooms
  init_rooms();

  // Simulate the haunted house
  simulate_haunted_house();

  return 0;
}

// Haunted House Simulator functions
void init_events() {
  // Initialize the events array
  for (int i = 0; i < MAX_EVENT_DESCRIPTIONS; i++) {
    events[i].description = NULL;
    events[i].probability = 0;
  }

  // Add the events to the array
  num_events = 0;
  events[num_events].description = "You hear a creaking sound.";
  events[num_events].probability = 50;
  num_events++;
  events[num_events].description = "You see a shadow move out of the corner of your eye.";
  events[num_events].probability = 25;
  num_events++;
  events[num_events].description = "You feel a cold spot on your neck.";
  events[num_events].probability = 10;
  num_events++;
  events[num_events].description = "You hear a faint whisper.";
  events[num_events].probability = 5;
  num_events++;
  events[num_events].description = "You see a ghost!";
  events[num_events].probability = 1;
  num_events++;
}

void init_rooms() {
  // Initialize the rooms array
  for (int i = 0; i < NUM_ROOMS; i++) {
    rooms[i].name = NULL;
    for (int j = 0; j < MAX_EVENTS; j++) {
      rooms[i].events[j] = NULL;
    }
    rooms[i].num_events = 0;
  }

  // Add the rooms to the array
  rooms[0].name = "The Foyer";
  rooms[0].events[0] = &events[0];
  rooms[0].events[1] = &events[1];
  rooms[0].num_events = 2;
  rooms[1].name = "The Living Room";
  rooms[1].events[0] = &events[0];
  rooms[1].events[1] = &events[2];
  rooms[1].num_events = 2;
  rooms[2].name = "The Dining Room";
  rooms[2].events[0] = &events[0];
  rooms[2].events[1] = &events[3];
  rooms[2].num_events = 2;
  rooms[3].name = "The Kitchen";
  rooms[3].events[0] = &events[0];
  rooms[3].events[1] = &events[4];
  rooms[3].num_events = 2;
  rooms[4].name = "The Master Bedroom";
  rooms[4].events[0] = &events[0];
  rooms[4].events[1] = &events[4];
  rooms[4].num_events = 2;
  rooms[5].name = "The Attic";
  rooms[5].events[0] = &events[0];
  rooms[5].events[1] = &events[4];
  rooms[5].num_events = 2;
}

void print_room(Room *room) {
  // Print the room name
  printf("%s\n", room->name);

  // Print the room events
  printf("Events:\n");
  for (int i = 0; i < room->num_events; i++) {
    printf("- %s\n", room->events[i]->description);
  }
}

void print_events(Room *room) {
  // Print the room events
  for (int i = 0; i < room->num_events; i++) {
    printf("%s\n", room->events[i]->description);
  }
}

void simulate_haunted_house() {
  // Get the starting room
  Room *room = &rooms[0];

  // Loop until the user quits
  while (true) {
    // Print the room
    print_room(room);

    // Get the user's input
    char input[100];
    printf("What do you want to do? ");
    scanf("%s", input);

    // Check if the user wants to quit
    if (strcmp(input, "quit") == 0) {
      break;
    }

    // Check if the user wants to see the events
    else if (strcmp(input, "events") == 0) {
      print_events(room);
    }

    // Check if the user wants to move to a different room
    else if (strcmp(input, "move") == 0) {
      // Get the destination room
      char destination[100];
      printf("Where do you want to go? ");
      scanf("%s", destination);

      // Find the destination room
      Room *destination_room = NULL;
      for (int i = 0; i < NUM_ROOMS; i++) {
        if (strcmp(rooms[i].name, destination) == 0) {
          destination_room = &rooms[i];
          break;
        }
      }

      // If the destination room was found, move to it
      if (destination_room != NULL) {
        room = destination_room;
      }

      // Otherwise, print an error message
      else {
        printf("Invalid destination.\n");
      }
    }

    // Otherwise, print an error message
    else {
      printf("Invalid input.\n");
    }
  }
}