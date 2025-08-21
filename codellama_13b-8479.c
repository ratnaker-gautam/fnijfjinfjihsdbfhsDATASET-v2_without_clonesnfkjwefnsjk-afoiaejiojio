//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: lively
// Hotel Management System

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure to represent a guest
struct guest {
  char name[50];
  char address[100];
  int room_number;
};

// Structure to represent a room
struct room {
  int room_number;
  int capacity;
  int occupied;
};

// Array of guest structures
struct guest guests[100];

// Array of room structures
struct room rooms[10];

// Function to add a guest to the system
void add_guest(char name[], char address[], int room_number) {
  // Find an empty spot in the array
  int i = 0;
  while (i < 100 && guests[i].name[0] != '\0') {
    i++;
  }

  // Add the guest to the array
  strcpy(guests[i].name, name);
  strcpy(guests[i].address, address);
  guests[i].room_number = room_number;
}

// Function to remove a guest from the system
void remove_guest(int room_number) {
  // Find the guest in the array
  int i = 0;
  while (i < 100 && guests[i].room_number != room_number) {
    i++;
  }

  // Remove the guest from the array
  memset(&guests[i], 0, sizeof(struct guest));
}

// Function to display the list of guests
void display_guests() {
  // Display the header
  printf("Name\tAddress\tRoom Number\n");

  // Loop through the array and display the guests
  for (int i = 0; i < 100; i++) {
    if (guests[i].name[0] != '\0') {
      printf("%s\t%s\t%d\n", guests[i].name, guests[i].address, guests[i].room_number);
    }
  }
}

// Function to display the list of rooms
void display_rooms() {
  // Display the header
  printf("Room Number\tCapacity\tOccupied\n");

  // Loop through the array and display the rooms
  for (int i = 0; i < 10; i++) {
    printf("%d\t%d\t%d\n", rooms[i].room_number, rooms[i].capacity, rooms[i].occupied);
  }
}

// Function to check if a room is available
int is_room_available(int room_number) {
  // Loop through the array and check if the room is available
  for (int i = 0; i < 10; i++) {
    if (rooms[i].room_number == room_number && rooms[i].occupied == 0) {
      return 1;
    }
  }

  // If no room is available, return 0
  return 0;
}

// Function to check if a guest is already in the system
int is_guest_in_system(char name[]) {
  // Loop through the array and check if the guest is already in the system
  for (int i = 0; i < 100; i++) {
    if (strcmp(guests[i].name, name) == 0) {
      return 1;
    }
  }

  // If the guest is not in the system, return 0
  return 0;
}

// Main function
int main() {
  // Initialize the guests and rooms arrays
  memset(guests, 0, sizeof(guests));
  memset(rooms, 0, sizeof(rooms));

  // Add some guests to the system
  add_guest("John", "123 Main St", 101);
  add_guest("Jane", "456 Elm St", 102);
  add_guest("Bob", "789 Oak St", 103);

  // Display the list of guests
  display_guests();

  // Display the list of rooms
  display_rooms();

  // Check if a room is available
  if (is_room_available(104)) {
    printf("Room 104 is available\n");
  } else {
    printf("Room 104 is not available\n");
  }

  // Check if a guest is already in the system
  if (is_guest_in_system("John")) {
    printf("John is already in the system\n");
  } else {
    printf("John is not in the system\n");
  }

  // Add a guest to the system
  add_guest("Mary", "321 Maple St", 104);

  // Display the list of guests
  display_guests();

  // Remove a guest from the system
  remove_guest(102);

  // Display the list of guests
  display_guests();

  // Remove a room from the system
  memset(&rooms[1], 0, sizeof(struct room));

  // Display the list of rooms
  display_rooms();

  return 0;
}