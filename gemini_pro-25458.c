//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: expert-level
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

// Define the hotel structure
typedef struct {
  int room_number;
  room_type type;
  int capacity;
  float price;
  guest_status status;
  char guest_name[50];
  char guest_contact[20];
} room;

// Define the hotel database
room hotel_database[MAX_ROOMS];

// Initialize the hotel database
void initialize_hotel_database() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    hotel_database[i].room_number = i + 1;
    hotel_database[i].type = STANDARD;
    hotel_database[i].capacity = 2;
    hotel_database[i].price = 100.0;
    hotel_database[i].status = CHECKED_OUT;
    strcpy(hotel_database[i].guest_name, "");
    strcpy(hotel_database[i].guest_contact, "");
  }
}

// Display the main menu
void display_main_menu() {
  printf("\n\nHOTEL MANAGEMENT SYSTEM\n");
  printf("------------------------\n");
  printf("1. Check In\n");
  printf("2. Check Out\n");
  printf("3. Display Room Status\n");
  printf("4. Exit\n");
  printf("Enter your choice: ");
}

// Get the user's choice
int get_user_choice() {
  int choice;
  scanf("%d", &choice);
  return choice;
}

// Check in a guest
void check_in_guest() {
  int room_number;
  char guest_name[50];
  char guest_contact[20];

  printf("Enter the room number: ");
  scanf("%d", &room_number);

  if (room_number < 1 || room_number > MAX_ROOMS) {
    printf("Invalid room number.\n");
    return;
  }

  if (hotel_database[room_number - 1].status == CHECKED_IN) {
    printf("Room is already occupied.\n");
    return;
  }

  printf("Enter the guest name: ");
  scanf("%s", guest_name);

  printf("Enter the guest contact number: ");
  scanf("%s", guest_contact);

  hotel_database[room_number - 1].status = CHECKED_IN;
  strcpy(hotel_database[room_number - 1].guest_name, guest_name);
  strcpy(hotel_database[room_number - 1].guest_contact, guest_contact);

  printf("Guest checked in successfully.\n");
}

// Check out a guest
void check_out_guest() {
  int room_number;

  printf("Enter the room number: ");
  scanf("%d", &room_number);

  if (room_number < 1 || room_number > MAX_ROOMS) {
    printf("Invalid room number.\n");
    return;
  }

  if (hotel_database[room_number - 1].status == CHECKED_OUT) {
    printf("Room is already empty.\n");
    return;
  }

  hotel_database[room_number - 1].status = CHECKED_OUT;
  strcpy(hotel_database[room_number - 1].guest_name, "");
  strcpy(hotel_database[room_number - 1].guest_contact, "");

  printf("Guest checked out successfully.\n");
}

// Display the room status
void display_room_status() {
  printf("\n\nROOM STATUS\n");
  printf("------------------------\n");
  printf("Room\tType\tCapacity\tPrice\tStatus\tGuest Name\tGuest Contact\n");
  for (int i = 0; i < MAX_ROOMS; i++) {
    printf("%d\t", hotel_database[i].room_number);
    switch (hotel_database[i].type) {
      case STANDARD:
        printf("STANDARD\t");
        break;
      case DELUXE:
        printf("DELUXE\t");
        break;
      case SUITE:
        printf("SUITE\t");
        break;
    }
    printf("%d\t", hotel_database[i].capacity);
    printf("%.2f\t", hotel_database[i].price);
    switch (hotel_database[i].status) {
      case CHECKED_IN:
        printf("CHECKED_IN\t");
        break;
      case CHECKED_OUT:
        printf("CHECKED_OUT\t");
        break;
    }
    printf("%s\t", hotel_database[i].guest_name);
    printf("%s\n", hotel_database[i].guest_contact);
  }
}

// Main function
int main() {
  // Initialize the hotel database
  initialize_hotel_database();

  // Display the main menu
  display_main_menu();

  // Get the user's choice
  int choice = get_user_choice();

  // Loop until the user exits
  while (choice != 4) {
    switch (choice) {
      case 1:
        check_in_guest();
        break;
      case 2:
        check_out_guest();
        break;
      case 3:
        display_room_status();
        break;
      default:
        printf("Invalid choice.\n");
    }

    // Display the main menu
    display_main_menu();

    // Get the user's choice
    choice = get_user_choice();
  }

  return 0;
}