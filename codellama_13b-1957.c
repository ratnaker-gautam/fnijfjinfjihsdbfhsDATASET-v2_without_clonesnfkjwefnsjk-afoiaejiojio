//Code Llama-13B DATASET v1.0 Category: Text-Based Adventure Game ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_INPUT_LENGTH 256
#define MAX_ROOMS 10

typedef struct {
  int x;
  int y;
  char* name;
  char* description;
  char* north;
  char* south;
  char* east;
  char* west;
} Room;

void print_room(Room* room) {
  printf("You are in the room \"%s\".\n", room->name);
  printf("%s\n", room->description);
  printf("You see exits to the %s, %s, %s, and %s.\n", room->north, room->south, room->east, room->west);
}

void move(Room* room, char* direction) {
  if (strcmp(direction, "north") == 0 && room->north != NULL) {
    print_room(room->north);
  } else if (strcmp(direction, "south") == 0 && room->south != NULL) {
    print_room(room->south);
  } else if (strcmp(direction, "east") == 0 && room->east != NULL) {
    print_room(room->east);
  } else if (strcmp(direction, "west") == 0 && room->west != NULL) {
    print_room(room->west);
  } else {
    printf("You can't go that way.\n");
  }
}

int main() {
  srand(time(NULL));

  Room rooms[MAX_ROOMS];
  int current_room = 0;
  char input[MAX_INPUT_LENGTH];

  // Initialize rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].x = rand() % 10;
    rooms[i].y = rand() % 10;
    rooms[i].name = "Room";
    rooms[i].description = "This is a room.";
    rooms[i].north = NULL;
    rooms[i].south = NULL;
    rooms[i].east = NULL;
    rooms[i].west = NULL;
  }

  // Connect rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    for (int j = 0; j < MAX_ROOMS; j++) {
      if (i != j && rooms[i].x == rooms[j].x && rooms[i].y == rooms[j].y - 1) {
        rooms[i].north = &rooms[j];
      } else if (i != j && rooms[i].x == rooms[j].x && rooms[i].y == rooms[j].y + 1) {
        rooms[i].south = &rooms[j];
      } else if (i != j && rooms[i].x == rooms[j].x - 1 && rooms[i].y == rooms[j].y) {
        rooms[i].west = &rooms[j];
      } else if (i != j && rooms[i].x == rooms[j].x + 1 && rooms[i].y == rooms[j].y) {
        rooms[i].east = &rooms[j];
      }
    }
  }

  // Start game
  print_room(&rooms[current_room]);
  while (1) {
    printf("What do you do? ");
    fgets(input, MAX_INPUT_LENGTH, stdin);
    input[strcspn(input, "\n")] = '\0';
    if (strcmp(input, "look") == 0) {
      print_room(&rooms[current_room]);
    } else if (strcmp(input, "move") == 0) {
      printf("Where do you want to go? ");
      fgets(input, MAX_INPUT_LENGTH, stdin);
      input[strcspn(input, "\n")] = '\0';
      move(&rooms[current_room], input);
    } else if (strcmp(input, "quit") == 0) {
      break;
    } else {
      printf("I don't understand.\n");
    }
  }

  return 0;
}