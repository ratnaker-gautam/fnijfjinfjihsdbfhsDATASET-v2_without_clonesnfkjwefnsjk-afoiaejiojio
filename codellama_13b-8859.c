//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: shape shifting
// Haunted House Simulator
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure for a haunted house room
struct Room {
  int id;
  char name[50];
  char description[100];
};

// Function to print a room's description
void print_room(struct Room *room) {
  printf("You are in room %d, %s\n", room->id, room->name);
  printf("Description: %s\n", room->description);
}

// Function to get a random room
struct Room *get_random_room(struct Room *rooms, int num_rooms) {
  srand(time(NULL));
  int random_room_id = rand() % num_rooms;
  return &rooms[random_room_id];
}

// Function to get a random direction
char get_random_direction() {
  srand(time(NULL));
  int random_direction = rand() % 4;
  switch (random_direction) {
    case 0:
      return 'n';
    case 1:
      return 's';
    case 2:
      return 'e';
    case 3:
      return 'w';
  }
}

// Function to move to a random room
void move_to_random_room(struct Room *rooms, int num_rooms, struct Room *current_room) {
  struct Room *next_room = get_random_room(rooms, num_rooms);
  current_room->id = next_room->id;
  strcpy(current_room->name, next_room->name);
  strcpy(current_room->description, next_room->description);
}

// Function to move in a random direction
void move_in_random_direction(struct Room *rooms, int num_rooms, struct Room *current_room) {
  char direction = get_random_direction();
  switch (direction) {
    case 'n':
      if (current_room->id > 0) {
        current_room->id--;
        strcpy(current_room->name, rooms[current_room->id].name);
        strcpy(current_room->description, rooms[current_room->id].description);
      }
      break;
    case 's':
      if (current_room->id < num_rooms - 1) {
        current_room->id++;
        strcpy(current_room->name, rooms[current_room->id].name);
        strcpy(current_room->description, rooms[current_room->id].description);
      }
      break;
    case 'e':
      if (current_room->id % 2 == 0) {
        current_room->id++;
        strcpy(current_room->name, rooms[current_room->id].name);
        strcpy(current_room->description, rooms[current_room->id].description);
      }
      break;
    case 'w':
      if (current_room->id % 2 == 1) {
        current_room->id--;
        strcpy(current_room->name, rooms[current_room->id].name);
        strcpy(current_room->description, rooms[current_room->id].description);
      }
      break;
  }
}

int main() {
  struct Room rooms[] = {
    {1, "Living Room", "You are in the living room. There is a couch and a TV."},
    {2, "Kitchen", "You are in the kitchen. There is a stove and a refrigerator."},
    {3, "Bedroom", "You are in the bedroom. There is a bed and a dresser."},
    {4, "Hallway", "You are in the hallway. There are two doors, one to the living room and one to the bedroom."},
    {5, "Staircase", "You are at the bottom of the staircase. There is a door to the living room and a door to the bedroom."}
  };
  int num_rooms = sizeof(rooms) / sizeof(struct Room);
  struct Room current_room = {1, "Living Room", "You are in the living room. There is a couch and a TV."};

  while (1) {
    print_room(&current_room);
    char input = getchar();
    if (input == 'q') {
      break;
    } else if (input == 'm') {
      move_to_random_room(rooms, num_rooms, &current_room);
    } else if (input == 'd') {
      move_in_random_direction(rooms, num_rooms, &current_room);
    }
  }

  return 0;
}