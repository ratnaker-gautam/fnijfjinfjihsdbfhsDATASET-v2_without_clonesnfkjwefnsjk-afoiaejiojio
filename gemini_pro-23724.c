//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 200

// Define the room types
typedef enum {
  SINGLE,
  DOUBLE,
  SUITE
} room_type;

// Define the guest status
typedef enum {
  CHECKED_IN,
  CHECKED_OUT
} guest_status;

// Define the hotel structure
typedef struct {
  int room_number;
  room_type type;
  double price;
  guest_status status;
  char guest_name[50];
} room;

// Define the hotel database
room hotel[MAX_ROOMS];

// Initialize the hotel database
void initialize_hotel() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    hotel[i].room_number = i + 1;
    hotel[i].type = SINGLE;
    hotel[i].price = 100.0;
    hotel[i].status = CHECKED_OUT;
    strcpy(hotel[i].guest_name, "");
  }
}

// Check in a guest
void check_in_guest(int room_number, char *guest_name) {
  // Check if the room is available
  if (hotel[room_number - 1].status == CHECKED_OUT) {
    // Set the room status to CHECKED_IN
    hotel[room_number - 1].status = CHECKED_IN;

    // Set the guest name
    strcpy(hotel[room_number - 1].guest_name, guest_name);

    // Print a confirmation message
    printf("Guest %s checked in to room %d.\n", guest_name, room_number);
  } else {
    // Print an error message
    printf("Room %d is not available.\n", room_number);
  }
}

// Check out a guest
void check_out_guest(int room_number) {
  // Check if the room is occupied
  if (hotel[room_number - 1].status == CHECKED_IN) {
    // Set the room status to CHECKED_OUT
    hotel[room_number - 1].status = CHECKED_OUT;

    // Clear the guest name
    strcpy(hotel[room_number - 1].guest_name, "");

    // Print a confirmation message
    printf("Guest checked out of room %d.\n", room_number);
  } else {
    // Print an error message
    printf("Room %d is not occupied.\n", room_number);
  }
}

// Print the hotel status
void print_hotel_status() {
  printf("Hotel Status:\n");
  for (int i = 0; i < MAX_ROOMS; i++) {
    printf("Room %d: ", hotel[i].room_number);
    switch (hotel[i].type) {
      case SINGLE:
        printf("Single");
        break;
      case DOUBLE:
        printf("Double");
        break;
      case SUITE:
        printf("Suite");
        break;
    }
    printf(", $%.2f, ", hotel[i].price);
    switch (hotel[i].status) {
      case CHECKED_IN:
        printf("Checked in, %s\n", hotel[i].guest_name);
        break;
      case CHECKED_OUT:
        printf("Checked out\n");
        break;
    }
  }
}

int main() {
  // Initialize the hotel database
  initialize_hotel();

  // Check in a guest
  check_in_guest(1, "John Doe");

  // Check out a guest
  check_out_guest(1);

  // Print the hotel status
  print_hotel_status();

  return 0;
}