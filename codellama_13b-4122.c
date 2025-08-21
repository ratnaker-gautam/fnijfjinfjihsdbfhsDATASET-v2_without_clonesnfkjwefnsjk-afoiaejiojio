//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20
#define MAX_ROOMS 100

typedef struct {
  char name[MAX_NAME_LENGTH];
  int room_number;
  int price;
  int discount;
} Room;

void print_rooms(Room *rooms, int num_rooms) {
  for (int i = 0; i < num_rooms; i++) {
    printf("Room %d: %s\n", rooms[i].room_number, rooms[i].name);
  }
}

int main() {
  Room rooms[MAX_ROOMS];
  int num_rooms = 0;

  // Initialize the rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].room_number = i + 1;
    rooms[i].price = 100 + i * 50;
    rooms[i].discount = 0;
  }

  // Print the rooms
  print_rooms(rooms, MAX_ROOMS);

  // Take input for the reservation
  int room_number;
  char name[MAX_NAME_LENGTH];
  printf("Enter the room number: ");
  scanf("%d", &room_number);
  printf("Enter your name: ");
  scanf("%s", name);

  // Find the room with the given number
  int found = 0;
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].room_number == room_number) {
      found = 1;
      break;
    }
  }

  // If the room is found, update the discount
  if (found) {
    rooms[room_number - 1].discount = 10;
  }

  // Print the rooms again
  print_rooms(rooms, MAX_ROOMS);

  return 0;
}