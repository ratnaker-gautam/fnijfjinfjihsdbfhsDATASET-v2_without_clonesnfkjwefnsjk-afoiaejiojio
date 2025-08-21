//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROOMS 10

typedef struct Room {
  int number;
  char status;
  int occupied_by;
} Room;

Room rooms[MAX_ROOMS];

void init_rooms() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].number = i + 1;
    rooms[i].status = 'A';
    rooms[i].occupied_by = -1;
  }
}

int check_room_availability(int room_number) {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].number == room_number && rooms[i].status == 'A') {
      return 1;
    }
  }
  return 0;
}

void book_room(int room_number, int guest_id) {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].number == room_number && rooms[i].status == 'A') {
      rooms[i].status = 'O';
      rooms[i].occupied_by = guest_id;
      printf("Room %d booked by guest %d\n", rooms[i].number, guest_id);
      return;
    }
  }
  printf("Error: Room not found\n");
}

int main() {
  init_rooms();

  book_room(1, 101);
  book_room(3, 102);

  if (check_room_availability(2)) {
    book_room(2, 103);
  } else {
    printf("Room 2 is not available\n");
  }

  return 0;
}