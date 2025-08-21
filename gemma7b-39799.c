//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_GUESTS 2

typedef struct Room {
  int number;
  char type;
  int available;
  struct Guest {
    char name[MAX_GUESTS];
    int room_number;
  } guests[MAX_GUESTS];
} Room;

Room rooms[MAX_ROOMS];

void init_rooms() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].number = i + 1;
    rooms[i].type = 'A' + i;
    rooms[i].available = 1;
  }
}

void book_room(char *name, int room_number) {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].number == room_number && rooms[i].available) {
      rooms[i].available = 0;
      strcpy(rooms[i].guests[0].name, name);
      rooms[i].guests[0].room_number = room_number;
      return;
    }
  }
  printf("Error: Room not available.\n");
}

void list_available_rooms() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].available) {
      printf("Room %d - Type: %c\n", rooms[i].number, rooms[i].type);
    }
  }
}

int main() {
  init_rooms();
  book_room("John Doe", 1);
  book_room("Jane Doe", 3);
  list_available_rooms();
  return 0;
}