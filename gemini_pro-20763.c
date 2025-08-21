//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: satisfied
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
  CHECKING_IN,
  CHECKED_IN,
  CHECKING_OUT,
  CHECKED_OUT
} guest_status;

// Define the room structure
typedef struct {
  int room_number;
  room_type type;
  int capacity;
  float price;
  guest_status status;
} room;

// Define the guest structure
typedef struct {
  int guest_id;
  char name[50];
  char address[100];
  char phone[20];
  char email[50];
  room *room;
  guest_status status;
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
    rooms[i].capacity = 2;
    rooms[i].price = 100.0;
    rooms[i].status = CHECKED_OUT;
  }

  // Initialize the guests
  for (int i = 0; i < MAX_GUESTS; i++) {
    guests[i].guest_id = i + 1;
    strcpy(guests[i].name, "");
    strcpy(guests[i].address, "");
    strcpy(guests[i].phone, "");
    strcpy(guests[i].email, "");
    guests[i].room = NULL;
    guests[i].status = CHECKED_OUT;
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

      // Update the guest status
      guest->status = CHECKED_IN;

      // Break out of the loop
      break;
    }
  }
}

// Check out a guest
void check_out_guest(guest *guest) {
  // Update the room status
  guest->room->status = CHECKED_OUT;

  // Update the guest status
  guest->status = CHECKED_OUT;

  // Set the guest's room to NULL
  guest->room = NULL;
}

// Display the list of rooms
void display_rooms() {
  printf("Room Number\tType\tCapacity\tPrice\tStatus\n");
  for (int i = 0; i < MAX_ROOMS; i++) {
    printf("%d\t\t", rooms[i].room_number);
    switch (rooms[i].type) {
      case STANDARD:
        printf("Standard\t");
        break;
      case DELUXE:
        printf("Deluxe\t");
        break;
      case SUITE:
        printf("Suite\t");
        break;
    }
    printf("%d\t\t", rooms[i].capacity);
    printf("%.2f\t", rooms[i].price);
    switch (rooms[i].status) {
      case CHECKING_IN:
        printf("Checking In\t");
        break;
      case CHECKED_IN:
        printf("Checked In\t");
        break;
      case CHECKING_OUT:
        printf("Checking Out\t");
        break;
      case CHECKED_OUT:
        printf("Checked Out\t");
        break;
    }
    printf("\n");
  }
}

// Display the list of guests
void display_guests() {
  printf("Guest ID\tName\t\tAddress\t\tPhone\t\tEmail\t\tRoom Number\tStatus\n");
  for (int i = 0; i < MAX_GUESTS; i++) {
    printf("%d\t\t", guests[i].guest_id);
    printf("%s\t\t", guests[i].name);
    printf("%s\t\t", guests[i].address);
    printf("%s\t\t", guests[i].phone);
    printf("%s\t\t", guests[i].email);
    if (guests[i].room != NULL) {
      printf("%d\t\t", guests[i].room->room_number);
    } else {
      printf("N/A\t\t");
    }
    switch (guests[i].status) {
      case CHECKING_IN:
        printf("Checking In\t");
        break;
      case CHECKED_IN:
        printf("Checked In\t");
        break;
      case CHECKING_OUT:
        printf("Checking Out\t");
        break;
      case CHECKED_OUT:
        printf("Checked Out\t");
        break;
    }
    printf("\n");
  }
}

// Main function
int main() {
  // Initialize the hotel management system
  initialize_hotel();

  // Display the list of rooms
  printf("List of Rooms:\n");
  display_rooms();

  // Display the list of guests
  printf("\nList of Guests:\n");
  display_guests();

  // Check in a guest
  guest guest1;
  strcpy(guest1.name, "John Doe");
  strcpy(guest1.address, "123 Main Street");
  strcpy(guest1.phone, "555-1212");
  strcpy(guest1.email, "john.doe@example.com");
  check_in_guest(&guest1);

  // Display the list of guests
  printf("\nList of Guests After Check In:\n");
  display_guests();

  // Check out a guest
  check_out_guest(&guest1);

  // Display the list of guests
  printf("\nList of Guests After Check Out:\n");
  display_guests();

  return 0;
}