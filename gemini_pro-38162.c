//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_EXITS 3

typedef struct {
  char* name;
  char* description;
  int num_exits;
  int exits[MAX_EXITS];
} Room;

typedef struct {
  char* name;
  char* description;
  Room* location;
} Player;

Room rooms[MAX_ROOMS];
Player player;

void init_game() {
  // Create the rooms.
  rooms[0].name = "The Foyer";
  rooms[0].description = "You are standing in the foyer of a large house. There is a door to the north and a door to the east.";
  rooms[0].num_exits = 2;
  rooms[0].exits[0] = 1;
  rooms[0].exits[1] = 2;

  rooms[1].name = "The Living Room";
  rooms[1].description = "You are standing in the living room. There is a door to the south and a door to the west.";
  rooms[1].num_exits = 2;
  rooms[1].exits[0] = 0;
  rooms[1].exits[1] = 3;

  rooms[2].name = "The Dining Room";
  rooms[2].description = "You are standing in the dining room. There is a door to the west and a door to the south.";
  rooms[2].num_exits = 2;
  rooms[2].exits[0] = 0;
  rooms[2].exits[1] = 4;

  rooms[3].name = "The Kitchen";
  rooms[3].description = "You are standing in the kitchen. There is a door to the east.";
  rooms[3].num_exits = 1;
  rooms[3].exits[0] = 1;

  rooms[4].name = "The Master Bedroom";
  rooms[4].description = "You are standing in the master bedroom. There is a door to the north.";
  rooms[4].num_exits = 1;
  rooms[4].exits[0] = 2;

  // Create the player.
  player.name = "The Player";
  player.description = "You are standing in the foyer of a large house.";
  player.location = &rooms[0];
}

void print_room() {
  printf("%s\n", player.location->name);
  printf("%s\n", player.location->description);
  printf("Exits:\n");
  for (int i = 0; i < player.location->num_exits; i++) {
    printf("  %s\n", rooms[player.location->exits[i]].name);
  }
}

void move_player(char* direction) {
  for (int i = 0; i < player.location->num_exits; i++) {
    if (strcmp(direction, rooms[player.location->exits[i]].name) == 0) {
      player.location = &rooms[player.location->exits[i]];
      return;
    }
  }
  printf("You can't go that way.\n");
}

int main() {
  init_game();
  while (1) {
    print_room();
    char input[100];
    printf("> ");
    fgets(input, sizeof(input), stdin);
    strtok(input, "\n");
    move_player(input);
  }
  return 0;
}