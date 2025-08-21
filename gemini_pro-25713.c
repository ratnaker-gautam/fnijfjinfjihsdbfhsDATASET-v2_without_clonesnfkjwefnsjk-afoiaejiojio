//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROOMS 7
#define SIZE 256

typedef struct _room {
  char *name;
  char *desc;
  int exits[4];  // N, E, S, W
} Room;

Room rooms[ROOMS] = {
  { "The Foyer", "A grand entrance hall with a sweeping staircase leading up to the second floor.", {1, 2, 3, 4}},
  { "The Living Room", "A spacious room with comfortable sofas and a crackling fireplace.", {0, 5, 3, 6}},
  { "The Conservatory", "A bright and airy room filled with exotic plants and flowers.", {0, 5, 1, 6}},
  { "The Dining Room", "An elegant room with a long dining table and crystal chandeliers.", {0, 5, 1, 2}},
  { "The Library", "A cozy room with floor-to-ceiling bookshelves and a crackling fire in the hearth.", {0, 6, 3, 2}},
  { "The Master Bedroom", "A large and luxurious room with a king-sized bed and a private balcony.", {1, 0, 3, 0}},
  { "The Guest Bedroom", "A modest but comfortable room with twin beds and a small desk.", {1, 0, 3, 0}}
};

int currentRoom = 0;

void printRoom(Room *room) {
  printf("You are in %s.\n", room->name);
  printf("%s\n", room->desc);
  printf("Exits: ");
  for (int i = 0; i < 4; i++) {
    if (room->exits[i] != -1) {
      printf("%s ", rooms[room->exits[i]].name);
    }
  }
  printf("\n");
}

int main() {
  char input[SIZE];
  
  while (1) {
    printRoom(&rooms[currentRoom]);
    printf("Enter a command: ");
    fgets(input, SIZE, stdin);
    
    if (strcmp(input, "n\n") == 0) {
      if (rooms[currentRoom].exits[0] != -1) {
        currentRoom = rooms[currentRoom].exits[0];
      } else {
        printf("There is no exit to the north.\n");
      }
    } else if (strcmp(input, "e\n") == 0) {
      if (rooms[currentRoom].exits[1] != -1) {
        currentRoom = rooms[currentRoom].exits[1];
      } else {
        printf("There is no exit to the east.\n");
      }
    } else if (strcmp(input, "s\n") == 0) {
      if (rooms[currentRoom].exits[2] != -1) {
        currentRoom = rooms[currentRoom].exits[2];
      } else {
        printf("There is no exit to the south.\n");
      }
    } else if (strcmp(input, "w\n") == 0) {
      if (rooms[currentRoom].exits[3] != -1) {
        currentRoom = rooms[currentRoom].exits[3];
      } else {
        printf("There is no exit to the west.\n");
      }
    } else if (strcmp(input, "quit\n") == 0) {
      break;
    } else {
      printf("Invalid command.\n");
    }
  }
  
  return 0;
}