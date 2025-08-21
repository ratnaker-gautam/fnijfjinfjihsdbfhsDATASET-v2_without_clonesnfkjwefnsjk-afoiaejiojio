//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_GUESTS 2

typedef struct Room {
  int number;
  char status;
  struct Guest {
    char name[MAX_GUESTS];
  } guests[MAX_GUESTS];
} Room;

Room rooms[MAX_ROOMS];

void initialize() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].number = i + 1;
    rooms[i].status = 'O';
  }
}

void book_room(char name, int room_number) {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].number == room_number && rooms[i].status == 'O') {
      rooms[i].status = 'B';
      strcpy(rooms[i].guests[0].name, name);
      return;
    }
  }

  printf("Sorry, room not available.\n");
}

void list_available_rooms() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].status == 'O') {
      printf("Room %d: Available\n", rooms[i].number);
    }
  }
}

int main() {
  initialize();

  book_room("John Doe", 1);
  book_room("Jane Doe", 2);

  list_available_rooms();

  return 0;
}