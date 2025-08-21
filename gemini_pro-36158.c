//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 100

// Define the structure of a room
typedef struct Room {
  int roomNumber;
  char roomType;
  int isOccupied;
  int numGuests;
  char guestNames[MAX_GUESTS][50];
} Room;

// Define the structure of a guest
typedef struct Guest {
  char firstName[50];
  char lastName[50];
  char email[50];
  char phoneNumber[50];
} Guest;

// Define the hotel's rooms
Room rooms[MAX_ROOMS];

// Define the hotel's guests
Guest guests[MAX_GUESTS];

// Initialize the hotel's rooms
void initializeRooms() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].roomNumber = i + 1;
    rooms[i].roomType = 'S'; // Single room
    rooms[i].isOccupied = 0;
    rooms[i].numGuests = 0;
  }
}

// Initialize the hotel's guests
void initializeGuests() {
  for (int i = 0; i < MAX_GUESTS; i++) {
    strcpy(guests[i].firstName, "");
    strcpy(guests[i].lastName, "");
    strcpy(guests[i].email, "");
    strcpy(guests[i].phoneNumber, "");
  }
}

// Print the hotel's rooms
void printRooms() {
  printf("Rooms:\n");
  for (int i = 0; i < MAX_ROOMS; i++) {
    printf("Room %d: ", rooms[i].roomNumber);
    if (rooms[i].isOccupied) {
      printf("Occupied by %s %s\n", rooms[i].guestNames[0], rooms[i].guestNames[1]);
    } else {
      printf("Available\n");
    }
  }
}

// Print the hotel's guests
void printGuests() {
  printf("Guests:\n");
  for (int i = 0; i < MAX_GUESTS; i++) {
    if (strlen(guests[i].firstName) > 0) {
      printf("%s %s: %s\n", guests[i].firstName, guests[i].lastName, guests[i].email);
    }
  }
}

// Find a room for a guest
Room* findRoomForGuest(Guest* guest) {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (!rooms[i].isOccupied && rooms[i].numGuests < 2) {
      return &rooms[i];
    }
  }

  return NULL;
}

// Check in a guest
void checkInGuest(Guest* guest) {
  Room* room = findRoomForGuest(guest);

  if (room == NULL) {
    printf("Sorry, there are no rooms available.\n");
    return;
  }

  room->isOccupied = 1;
  room->numGuests++;
  strcpy(room->guestNames[room->numGuests - 1], guest->firstName);
  strcpy(room->guestNames[room->numGuests - 1], guest->lastName);
}

// Check out a guest
void checkOutGuest(Guest* guest) {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].isOccupied && strcmp(rooms[i].guestNames[0], guest->firstName) == 0 && strcmp(rooms[i].guestNames[1], guest->lastName) == 0) {
      rooms[i].isOccupied = 0;
      rooms[i].numGuests = 0;
      strcpy(rooms[i].guestNames[0], "");
      strcpy(rooms[i].guestNames[1], "");
      break;
    }
  }
}

// Main function
int main() {
  // Initialize the hotel's rooms and guests
  initializeRooms();
  initializeGuests();

  // Create a new guest
  Guest guest1;
  strcpy(guest1.firstName, "Romeo");
  strcpy(guest1.lastName, "Montague");
  strcpy(guest1.email, "romeo@montague.com");
  strcpy(guest1.phoneNumber, "555-123-4567");

  // Check in the guest
  checkInGuest(&guest1);

  // Print the hotel's rooms and guests
  printRooms();
  printGuests();

  // Create a new guest
  Guest guest2;
  strcpy(guest2.firstName, "Juliet");
  strcpy(guest2.lastName, "Capulet");
  strcpy(guest2.email, "juliet@capulet.com");
  strcpy(guest2.phoneNumber, "555-234-5678");

  // Check in the guest
  checkInGuest(&guest2);

  // Print the hotel's rooms and guests
  printRooms();
  printGuests();

  // Check out the first guest
  checkOutGuest(&guest1);

  // Print the hotel's rooms and guests
  printRooms();
  printGuests();

  return 0;
}