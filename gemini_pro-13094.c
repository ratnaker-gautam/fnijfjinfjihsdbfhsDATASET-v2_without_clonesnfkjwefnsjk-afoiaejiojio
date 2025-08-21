//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 500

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

// Define the hotel structure
typedef struct {
  int room_number;
  room_type type;
  float price;
  guest_status status;
  char guest_name[50];
} room;

// Define the hotel database
room hotel[MAX_ROOMS];

// Initialize the hotel database
void init_hotel() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    hotel[i].room_number = i + 1;
    hotel[i].type = STANDARD;
    hotel[i].price = 100.0;
    hotel[i].status = CHECKED_OUT;
    strcpy(hotel[i].guest_name, "");
  }
}

// Check in a guest
void check_in_guest(int room_number, char *guest_name) {
  // Check if the room is available
  if (hotel[room_number - 1].status == CHECKED_OUT) {
    // Update the guest information
    hotel[room_number - 1].status = CHECKED_IN;
    strcpy(hotel[room_number - 1].guest_name, guest_name);
    
    // Print a welcome message
    printf("Welcome to our hotel, %s!\n", guest_name);
  } else {
    // Print an error message
    printf("Sorry, the room is not available.\n");
  }
}

// Check out a guest
void check_out_guest(int room_number) {
  // Check if the guest is checked in
  if (hotel[room_number - 1].status == CHECKED_IN) {
    // Update the guest information
    hotel[room_number - 1].status = CHECKED_OUT;
    strcpy(hotel[room_number - 1].guest_name, "");
    
    // Print a goodbye message
    printf("Thank you for staying at our hotel!\n");
  } else {
    // Print an error message
    printf("Sorry, the guest is not checked in.\n");
  }
}

// Print the hotel status
void print_hotel_status() {
  printf("Hotel Status:\n");
  for (int i = 0; i < MAX_ROOMS; i++) {
    printf("Room %d: ", hotel[i].room_number);
    switch (hotel[i].status) {
      case CHECKED_IN:
        printf("Checked in, guest: %s\n", hotel[i].guest_name);
        break;
      case CHECKED_OUT:
        printf("Checked out\n");
        break;
    }
  }
}

// Main function
int main() {
  // Initialize the hotel database
  init_hotel();

  // Check in a guest
  check_in_guest(1, "John Doe");

  // Check out a guest
  check_out_guest(1);

  // Print the hotel status
  print_hotel_status();

  return 0;
}