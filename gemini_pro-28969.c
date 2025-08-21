//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 100

// Define the room types
enum room_type {
  STANDARD,
  DELUXE,
  SUITE
};

// Define the guest status
enum guest_status {
  CHECKED_IN,
  CHECKED_OUT
};

// Define the room structure
struct room {
  int room_number;
  enum room_type type;
  float price;
  enum guest_status status;
};

// Define the guest structure
struct guest {
  int guest_id;
  char name[50];
  char address[50];
  char phone_number[20];
  char email[50];
  enum guest_status status;
};

// Declare the array of rooms and guests
struct room rooms[MAX_ROOMS];
struct guest guests[MAX_GUESTS];

// Initialize the array of rooms and guests
void initialize_hotel() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].room_number = i + 1;
    rooms[i].type = STANDARD;
    rooms[i].price = 100.0;
    rooms[i].status = CHECKED_OUT;
  }

  for (int i = 0; i < MAX_GUESTS; i++) {
    guests[i].guest_id = i + 1;
    strcpy(guests[i].name, "Guest");
    strcpy(guests[i].address, "Unknown");
    strcpy(guests[i].phone_number, "0000000000");
    strcpy(guests[i].email, "unknown@example.com");
    guests[i].status = CHECKED_OUT;
  }
}

// Check in a guest
void check_in_guest() {
  // Get the guest's details
  int guest_id;
  int room_number;
  printf("Enter guest ID: ");
  scanf("%d", &guest_id);
  printf("Enter room number: ");
  scanf("%d", &room_number);

  // Find the guest and room
  struct guest *guest = &guests[guest_id - 1];
  struct room *room = &rooms[room_number - 1];

  // Check if the guest is already checked in
  if (guest->status == CHECKED_IN) {
    printf("Guest is already checked in.\n");
    return;
  }

  // Check if the room is available
  if (room->status == CHECKED_IN) {
    printf("Room is not available.\n");
    return;
  }

  // Check in the guest
  guest->status = CHECKED_IN;
  room->status = CHECKED_IN;

  // Print the check-in confirmation
  printf("Guest checked in successfully.\n");
}

// Check out a guest
void check_out_guest() {
  // Get the guest's details
  int guest_id;
  printf("Enter guest ID: ");
  scanf("%d", &guest_id);

  // Find the guest
  struct guest *guest = &guests[guest_id - 1];

  // Check if the guest is already checked out
  if (guest->status == CHECKED_OUT) {
    printf("Guest is already checked out.\n");
    return;
  }

  // Check out the guest
  guest->status = CHECKED_OUT;

  // Find the room occupied by the guest
  struct room *room = NULL;
  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].status == CHECKED_IN && rooms[i].room_number == guest->guest_id) {
      room = &rooms[i];
      break;
    }
  }

  // Check out the room
  if (room != NULL) {
    room->status = CHECKED_OUT;
  }

  // Print the check-out confirmation
  printf("Guest checked out successfully.\n");
}

// Display the list of rooms
void display_rooms() {
  printf("Room Number\tType\tPrice\tStatus\n");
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
    printf("%.2f\t", rooms[i].price);
    switch (rooms[i].status) {
      case CHECKED_IN:
        printf("Checked In\n");
        break;
      case CHECKED_OUT:
        printf("Checked Out\n");
        break;
    }
  }
}

// Display the list of guests
void display_guests() {
  printf("Guest ID\tName\tAddress\tPhone Number\tEmail\tStatus\n");
  for (int i = 0; i < MAX_GUESTS; i++) {
    printf("%d\t\t", guests[i].guest_id);
    printf("%s\t", guests[i].name);
    printf("%s\t", guests[i].address);
    printf("%s\t", guests[i].phone_number);
    printf("%s\t", guests[i].email);
    switch (guests[i].status) {
      case CHECKED_IN:
        printf("Checked In\n");
        break;
      case CHECKED_OUT:
        printf("Checked Out\n");
        break;
    }
  }
}

// Main function
int main() {
  // Initialize the hotel
  initialize_hotel();

  // Display the main menu
  int choice;
  while (1) {
    printf("\nHotel Management System\n");
    printf("1. Check in a guest\n");
    printf("2. Check out a guest\n");
    printf("3. Display the list of rooms\n");
    printf("4. Display the list of guests\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Perform the selected action
    switch (choice) {
      case 1:
        check_in_guest();
        break;
      case 2:
        check_out_guest();
        break;
      case 3:
        display_rooms();
        break;
      case 4:
        display_guests();
        break;
      case 5:
        exit(0);
      default:
        printf("Invalid choice.\n");
    }
  }

  return 0;
}