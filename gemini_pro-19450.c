//GEMINI-pro DATASET v1.0 Category: Text-Based Adventure Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_EXITS 4

typedef struct {
  char *name;
  char *description;
  int exits[MAX_EXITS];
  int num_exits;
} Room;

Room rooms[MAX_ROOMS];

int current_room;

void init_rooms() {
  // Room 1
  rooms[0].name = "The Foyer";
  rooms[0].description = "You are standing in the foyer of a large mansion. The room is well-lit and spacious, with a grand staircase leading up to the second floor. There are doors to the north, east, and west.";
  rooms[0].exits[0] = 1;  // North
  rooms[0].exits[1] = 2;  // East
  rooms[0].exits[2] = 3;  // West
  rooms[0].num_exits = 3;

  // Room 2
  rooms[1].name = "The Library";
  rooms[1].description = "You are standing in a large library. The shelves are lined with books from floor to ceiling. There is a large desk in the center of the room, and a comfortable armchair next to the fireplace.";
  rooms[1].exits[0] = 0;  // South
  rooms[1].exits[1] = 4;  // East
  rooms[1].num_exits = 2;

  // Room 3
  rooms[2].name = "The Dining Room";
  rooms[2].description = "You are standing in a large dining room. The table is set for a feast, and there is a large fireplace at one end of the room. There are doors to the north, east, and south.";
  rooms[2].exits[0] = 0;  // West
  rooms[2].exits[1] = 5;  // East
  rooms[2].exits[2] = 6;  // South
  rooms[2].num_exits = 3;

  // Room 4
  rooms[3].name = "The Conservatory";
  rooms[3].description = "You are standing in a large conservatory. The room is filled with plants and flowers, and there is a small fountain in the center. There are doors to the west and south.";
  rooms[3].exits[0] = 1;  // West
  rooms[3].exits[1] = 7;  // South
  rooms[3].num_exits = 2;

  // Room 5
  rooms[4].name = "The Ballroom";
  rooms[4].description = "You are standing in a large ballroom. The floor is polished wood, and there is a large chandelier hanging from the ceiling. There are doors to the west, east, and north.";
  rooms[4].exits[0] = 2;  // West
  rooms[4].exits[1] = 8;  // East
  rooms[4].exits[2] = 9;  // North
  rooms[4].num_exits = 3;

  // Room 6
  rooms[5].name = "The Kitchen";
  rooms[5].description = "You are standing in a large kitchen. There is a large stove, a refrigerator, and a sink. There is a door to the north.";
  rooms[5].exits[0] = 2;  // North
  rooms[5].num_exits = 1;

  // Room 7
  rooms[6].name = "The Master Bedroom";
  rooms[6].description = "You are standing in a large master bedroom. There is a large bed, a dresser, and a nightstand. There is a door to the north.";
  rooms[6].exits[0] = 3;  // North
  rooms[6].num_exits = 1;

  // Room 8
  rooms[7].name = "The Guest Room";
  rooms[7].description = "You are standing in a large guest room. There is a bed, a dresser, and a nightstand. There is a door to the west.";
  rooms[7].exits[0] = 4;  // West
  rooms[7].num_exits = 1;

  // Room 9
  rooms[8].name = "The Attic";
  rooms[8].description = "You are standing in a large attic. There is a lot of dust and cobwebs, and there are some old boxes and furniture stored here. There is a door to the south.";
  rooms[8].exits[0] = 4;  // South
  rooms[8].num_exits = 1;

  // Room 10
  rooms[9].name = "The Basement";
  rooms[9].description = "You are standing in a large basement. There is a lot of dirt and cobwebs, and there are some old tools and machinery stored here. There is a door to the north.";
  rooms[9].exits[0] = 5;  // North
  rooms[9].num_exits = 1;
}

void print_room() {
  printf("%s\n", rooms[current_room].description);
  printf("Exits: ");
  for (int i = 0; i < rooms[current_room].num_exits; i++) {
    printf("%s ", rooms[rooms[current_room].exits[i]].name);
  }
  printf("\n");
}

void process_command(char *command) {
  if (strcmp(command, "north") == 0) {
    if (rooms[current_room].exits[0] != -1) {
      current_room = rooms[current_room].exits[0];
      print_room();
    } else {
      printf("You can't go that way.\n");
    }
  } else if (strcmp(command, "east") == 0) {
    if (rooms[current_room].exits[1] != -1) {
      current_room = rooms[current_room].exits[1];
      print_room();
    } else {
      printf("You can't go that way.\n");
    }
  } else if (strcmp(command, "south") == 0) {
    if (rooms[current_room].exits[2] != -1) {
      current_room = rooms[current_room].exits[2];
      print_room();
    } else {
      printf("You can't go that way.\n");
    }
  } else if (strcmp(command, "west") == 0) {
    if (rooms[current_room].exits[3] != -1) {
      current_room = rooms[current_room].exits[3];
      print_room();
    } else {
      printf("You can't go that way.\n");
    }
  } else {
    printf("I don't understand that command.\n");
  }
}

int main() {
  init_rooms();
  current_room = 0;
  print_room();

  char command[100];
  while (1) {
    printf("> ");
    scanf("%s", command);
    process_command(command);
  }

  return 0;
}