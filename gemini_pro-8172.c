//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests that the hotel can accommodate
#define MAX_ROOMS 100
#define MAX_GUESTS 500

// Define the data structures for the hotel rooms and guests
typedef struct Room {
  int room_number;
  int capacity;
  int availability;
  double price;
} Room;

typedef struct Guest {
  int guest_id;
  char first_name[50];
  char last_name[50];
  int room_number;
  int check_in_date;
  int check_out_date;
} Guest;

// Define the function prototypes
void create_room(Room *room, int room_number, int capacity, double price);
void display_room(Room *room);
void create_guest(Guest *guest, int guest_id, char *first_name, char *last_name, int room_number, int check_in_date, int check_out_date);
void display_guest(Guest *guest);
void book_room(Room *room, Guest *guest, int check_in_date, int check_out_date);
void cancel_booking(Room *room, Guest *guest);

// Main function
int main() {
  // Create an array of rooms
  Room rooms[MAX_ROOMS];

  // Initialize the rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    create_room(&rooms[i], i + 1, 2, 100.0);
  }

  // Create an array of guests
  Guest guests[MAX_GUESTS];

  // Initialize the guests
  for (int i = 0; i < MAX_GUESTS; i++) {
    create_guest(&guests[i], i + 1, "John", "Doe", 0, 0, 0);
  }

  // Book a room for a guest
  book_room(&rooms[0], &guests[0], 20230301, 20230305);

  // Cancel the booking
  cancel_booking(&rooms[0], &guests[0]);

  // Display the rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    display_room(&rooms[i]);
  }

  // Display the guests
  for (int i = 0; i < MAX_GUESTS; i++) {
    display_guest(&guests[i]);
  }

  return 0;
}

// Function to create a room
void create_room(Room *room, int room_number, int capacity, double price) {
  room->room_number = room_number;
  room->capacity = capacity;
  room->availability = 1;
  room->price = price;
}

// Function to display a room
void display_room(Room *room) {
  printf("Room Number: %d\n", room->room_number);
  printf("Capacity: %d\n", room->capacity);
  printf("Availability: %d\n", room->availability);
  printf("Price: $%.2f\n", room->price);
  printf("\n");
}

// Function to create a guest
void create_guest(Guest *guest, int guest_id, char *first_name, char *last_name, int room_number, int check_in_date, int check_out_date) {
  guest->guest_id = guest_id;
  strcpy(guest->first_name, first_name);
  strcpy(guest->last_name, last_name);
  guest->room_number = room_number;
  guest->check_in_date = check_in_date;
  guest->check_out_date = check_out_date;
}

// Function to display a guest
void display_guest(Guest *guest) {
  printf("Guest ID: %d\n", guest->guest_id);
  printf("First Name: %s\n", guest->first_name);
  printf("Last Name: %s\n", guest->last_name);
  printf("Room Number: %d\n", guest->room_number);
  printf("Check-In Date: %d\n", guest->check_in_date);
  printf("Check-Out Date: %d\n", guest->check_out_date);
  printf("\n");
}

// Function to book a room
void book_room(Room *room, Guest *guest, int check_in_date, int check_out_date) {
  if (room->availability == 1) {
    room->availability = 0;
    guest->room_number = room->room_number;
    guest->check_in_date = check_in_date;
    guest->check_out_date = check_out_date;
    printf("Room booked successfully!\n");
  } else {
    printf("Sorry, the room is not available.\n");
  }
}

// Function to cancel a booking
void cancel_booking(Room *room, Guest *guest) {
  if (guest->room_number != 0) {
    room->availability = 1;
    guest->room_number = 0;
    guest->check_in_date = 0;
    guest->check_out_date = 0;
    printf("Booking cancelled successfully!\n");
  } else {
    printf("Sorry, there is no booking to cancel.\n");
  }
}