//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_EXITS 4

typedef struct room {
  char *name;
  char *description;
  struct room *exits[MAX_EXITS];
} room;

room rooms[MAX_ROOMS];

int num_rooms = 0;

void add_room(char *name, char *description) {
  rooms[num_rooms].name = strdup(name);
  rooms[num_rooms].description = strdup(description);
  for (int i = 0; i < MAX_EXITS; i++) {
    rooms[num_rooms].exits[i] = NULL;
  }
  num_rooms++;
}

void connect_rooms(room *room1, room *room2, int exit1, int exit2) {
  room1->exits[exit1] = room2;
  room2->exits[exit2] = room1;
}

void print_room(room *room) {
  printf("%s\n", room->name);
  printf("%s\n", room->description);
  for (int i = 0; i < MAX_EXITS; i++) {
    if (room->exits[i] != NULL) {
      printf("Exit %d: %s\n", i + 1, room->exits[i]->name);
    }
  }
}

int main() {
  add_room("Foyer", "You are in the foyer of a large house. A grand staircase leads up to the second floor.");
  add_room("Living Room", "You are in a large living room. A fireplace crackles in the corner, and a large sofa faces the TV.");
  add_room("Kitchen", "You are in a spacious kitchen. A large island dominates the center of the room, and a breakfast nook is off to the side.");
  add_room("Dining Room", "You are in a formal dining room. A long table with chairs is set up for a large dinner party.");
  add_room("Master Bedroom", "You are in the master bedroom. A king-sized bed takes up most of the room, and a large window overlooks the backyard.");
  add_room("Guest Bedroom", "You are in a guest bedroom. A twin bed is against the wall, and a dresser holds a mirror and some clothes.");
  add_room("Bathroom", "You are in a bathroom. A sink, toilet, and shower are all present.");
  add_room("Attic", "You are in the attic. Boxes and old furniture are stacked against the walls, and a dusty old window lets in a dim light.");
  add_room("Basement", "You are in the basement. A workbench is in the corner, and a few old tools are scattered on the floor.");
  add_room("Garage", "You are in the garage. A car is parked in the center, and a few bikes are leaning against the wall.");

  connect_rooms(&rooms[0], &rooms[1], 0, 0);
  connect_rooms(&rooms[0], &rooms[2], 1, 0);
  connect_rooms(&rooms[0], &rooms[3], 2, 0);
  connect_rooms(&rooms[1], &rooms[4], 1, 0);
  connect_rooms(&rooms[2], &rooms[5], 1, 0);
  connect_rooms(&rooms[3], &rooms[6], 1, 0);
  connect_rooms(&rooms[4], &rooms[7], 2, 0);
  connect_rooms(&rooms[5], &rooms[8], 2, 0);
  connect_rooms(&rooms[6], &rooms[9], 2, 0);

  room *current_room = &rooms[0];

  while (1) {
    print_room(current_room);

    char input[100];
    printf("> ");
    fgets(input, 100, stdin);

    if (strcmp(input, "quit\n") == 0) {
      break;
    } else if (strcmp(input, "north\n") == 0) {
      if (current_room->exits[0] != NULL) {
        current_room = current_room->exits[0];
      } else {
        printf("There is no exit to the north.\n");
      }
    } else if (strcmp(input, "east\n") == 0) {
      if (current_room->exits[1] != NULL) {
        current_room = current_room->exits[1];
      } else {
        printf("There is no exit to the east.\n");
      }
    } else if (strcmp(input, "south\n") == 0) {
      if (current_room->exits[2] != NULL) {
        current_room = current_room->exits[2];
      } else {
        printf("There is no exit to the south.\n");
      }
    } else if (strcmp(input, "west\n") == 0) {
      if (current_room->exits[3] != NULL) {
        current_room = current_room->exits[3];
      } else {
        printf("There is no exit to the west.\n");
      }
    } else {
      printf("Invalid command.\n");
    }
  }

  return 0;
}