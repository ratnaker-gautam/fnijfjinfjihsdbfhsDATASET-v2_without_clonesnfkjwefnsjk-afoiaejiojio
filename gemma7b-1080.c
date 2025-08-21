//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100

typedef struct Room {
  int room_number;
  char status;
  char occupancy;
  char room_type;
  float price;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].room_number = i + 1;
    rooms[i].status = 'A';
    rooms[i].occupancy = 'N';
    rooms[i].room_type = 'D';
    rooms[i].price = 100.0f;
  }
}

void displayRooms() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    printf("Room Number: %d\n", rooms[i].room_number);
    printf("Status: %c\n", rooms[i].status);
    printf("Occupancy: %c\n", rooms[i].occupancy);
    printf("Room Type: %c\n", rooms[i].room_type);
    printf("Price: %.2f\n", rooms[i].price);
    printf("\n");
  }
}

void bookRoom() {
  int room_number;
  char name[50];
  char email[50];

  printf("Enter room number: ");
  scanf("%d", &room_number);

  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].room_number == room_number && rooms[i].status == 'A' && rooms[i].occupancy == 'N') {
      rooms[i].occupancy = 'Y';
      printf("Enter your name: ");
      scanf("%s", name);
      printf("Enter your email: ");
      scanf("%s", email);

      printf("Your booking is confirmed. Room number: %d, Name: %s, Email: %s\n", rooms[i].room_number, name, email);

      return;
    }
  }

  printf("Sorry, room is not available.\n");
}

int main() {
  initializeRooms();

  displayRooms();

  bookRoom();

  displayRooms();

  return 0;
}