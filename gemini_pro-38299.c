//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 1000

// Define the room types
typedef enum {
  STANDARD,
  DELUXE,
  SUITE
} room_type;

// Define the guest status
typedef enum {
  CHECKED_IN,
  CHECKED_OUT
} guest_status;

// Define the room structure
typedef struct {
  int room_number;
  room_type type;
  float price;
  guest_status status;
} room;

// Define the guest structure
typedef struct {
  int guest_id;
  char name[50];
  char address[100];
  char phone_number[20];
  room *room;
} guest;

// Create an array of rooms
room rooms[MAX_ROOMS];

// Create an array of guests
guest guests[MAX_GUESTS];

// Initialize the hotel management system
void initialize_hotel() {
  // Initialize the rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].room_number = i + 1;
    rooms[i].type = STANDARD;
    rooms[i].price = 100.0f;
    rooms[i].status = CHECKED_OUT;
  }

  // Initialize the guests
  for (int i = 0; i < MAX_GUESTS; i++) {
    guests[i].guest_id = i + 1;
    strcpy(guests[i].name, "Guest");
    strcpy(guests[i].address, "Unknown");
    strcpy(guests[i].phone_number, "Unknown");
    guests[i].room = NULL;
  }
}

// Check in a guest
void check_in_guest(guest *guest) {
  // Find an available room
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].status == CHECKED_OUT) {
      // Assign the room to the guest
      guest->room = &rooms[i];

      // Update the room status
      rooms[i].status = CHECKED_IN;

      // Print a confirmation message
      printf("Guest %s checked in to room %d.\n", guest->name, guest->room->room_number);
      return;
    }
  }

  // No rooms available
  printf("Sorry, no rooms available.\n");
}

// Check out a guest
void check_out_guest(guest *guest) {
  // Update the room status
  guest->room->status = CHECKED_OUT;

  // Print a confirmation message
  printf("Guest %s checked out of room %d.\n", guest->name, guest->room->room_number);
}

// Print the hotel status
void print_hotel_status() {
  // Print the room status
  printf("Room Status:\n");
  for (int i = 0; i < MAX_ROOMS; i++) {
    printf("\tRoom %d: %s\n", rooms[i].room_number, rooms[i].status == CHECKED_IN ? "Occupied" : "Available");
  }

  // Print the guest status
  printf("Guest Status:\n");
  for (int i = 0; i < MAX_GUESTS; i++) {
    printf("\tGuest %d: %s\n", guests[i].guest_id, guests[i].room == NULL ? "Checked out" : "Checked in");
  }
}

// Main function
int main() {
  // Initialize the hotel management system
  initialize_hotel();

  // Create a guest
  guest guest1;
  strcpy(guest1.name, "John Doe");
  strcpy(guest1.address, "123 Main Street");
  strcpy(guest1.phone_number, "555-1212");

  // Check in the guest
  check_in_guest(&guest1);

  // Print the hotel status
  print_hotel_status();

  // Check out the guest
  check_out_guest(&guest1);

  // Print the hotel status
  print_hotel_status();

  return 0;
}