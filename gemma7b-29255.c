//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROOMS 10

typedef struct Room {
  int number;
  char status;
  float rate;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].number = i + 1;
    rooms[i].status = 'O';
    rooms[i].rate = 100.0f;
  }
}

int findRoom(int number) {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].number == number) {
      return i;
    }
  }
  return -1;
}

void bookRoom(int number, char status, float rate) {
  int roomIndex = findRoom(number);
  if (roomIndex != -1) {
    rooms[roomIndex].status = status;
    rooms[roomIndex].rate = rate;
  }
}

int main() {
  initializeRooms();

  bookRoom(1, 'B', 120.0f);
  bookRoom(3, 'A', 150.0f);
  bookRoom(5, 'O', 100.0f);

  for (int i = 0; i < MAX_ROOMS; i++) {
    printf("Room %d: Status: %c, Rate: %.2f\n", rooms[i].number, rooms[i].status, rooms[i].rate);
  }

  return 0;
}