//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 1000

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
  int price;
  guest_status status;
  char guest_name[50];
} room;

// Define the hotel database
room hotel[MAX_ROOMS];

// Initialize the hotel database
void init_hotel() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    hotel[i].room_number = i + 1;
    hotel[i].type = SINGLE;
    hotel[i].price = 100;
    hotel[i].status = CHECKED_OUT;
    strcpy(hotel[i].guest_name, "");
  }
}

// Find an empty room
int find_empty_room() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (hotel[i].status == CHECKED_OUT) {
      return i;
    }
  }

  return -1;
}

// Check in a guest
void check_in_guest(char *name, room_type type) {
  int room_number = find_empty_room();

  if (room_number == -1) {
    printf("Sorry, there are no empty rooms available.\n");
    return;
  }

  strcpy(hotel[room_number].guest_name, name);
  hotel[room_number].type = type;
  hotel[room_number].status = CHECKED_IN;

  printf("Guest %s checked in to room %d.\n", name, hotel[room_number].room_number);
}

// Check out a guest
void check_out_guest(char *name) {
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (strcmp(hotel[i].guest_name, name) == 0) {
      hotel[i].status = CHECKED_OUT;
      strcpy(hotel[i].guest_name, "");

      printf("Guest %s checked out of room %d.\n", name, hotel[i].room_number);
      return;
    }
  }

  printf("Guest %s not found.\n", name);
}

// Print the hotel status
void print_hotel_status() {
  printf("Hotel Status:\n");
  printf("-----------------------------------------------------------------------------------------------------------------------------------------------------\n");
  printf("| Room Number | Type | Price | Status | Guest Name                                                                                                      |\n");
  printf("-----------------------------------------------------------------------------------------------------------------------------------------------------\n");
  for (int i = 0; i < MAX_ROOMS; i++) {
    printf("| %d          | ", hotel[i].room_number);
    switch (hotel[i].type) {
      case SINGLE:
        printf("Single | ");
        break;
      case DOUBLE:
        printf("Double | ");
        break;
      case SUITE:
        printf("Suite  | ");
        break;
    }
    printf("%d   | ", hotel[i].price);
    switch (hotel[i].status) {
      case CHECKED_IN:
        printf("Checked In  | ");
        break;
      case CHECKED_OUT:
        printf("Checked Out | ");
        break;
    }
    printf("%s |\n", hotel[i].guest_name);
  }
  printf("-----------------------------------------------------------------------------------------------------------------------------------------------------\n");
}

// Main function
int main() {
  // Initialize the hotel database
  init_hotel();

  // Check in some guests
  check_in_guest("John Smith", SINGLE);
  check_in_guest("Jane Doe", DOUBLE);
  check_in_guest("Bill Jones", SUITE);

  // Print the hotel status
  print_hotel_status();

  // Check out a guest
  check_out_guest("John Smith");

  // Print the hotel status
  print_hotel_status();

  return 0;
}