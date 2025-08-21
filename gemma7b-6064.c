//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: Dennis Ritchie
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
    int occupancy;
  } guests[MAX_GUESTS];
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].number = i + 1;
    rooms[i].status = 'O';
    for (int j = 0; j < MAX_GUESTS; j++) {
      rooms[i].guests[j].name[0] = '\0';
      rooms[i].guests[j].occupancy = 0;
    }
  }
}

int check_room_availability(int room_number) {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].number == room_number && rooms[i].status == 'O') {
      return 1;
    }
  }
  return 0;
}

void book_room(int room_number, char *guest_name, int occupancy) {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].number == room_number && rooms[i].status == 'O') {
      rooms[i].status = 'B';
      strcpy(rooms[i].guests[0].name, guest_name);
      rooms[i].guests[0].occupancy = occupancy;
      return;
    }
  }
  printf("Error: Room not available.\n");
}

int main() {
  initialize_rooms();

  book_room(1, "John Doe", 2);
  book_room(2, "Jane Doe", 1);

  if (check_room_availability(1)) {
    printf("Room 1 is available.\n");
  }

  return 0;
}