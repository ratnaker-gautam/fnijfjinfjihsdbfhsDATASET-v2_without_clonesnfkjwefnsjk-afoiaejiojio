//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: invasive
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
  room_type room_type;
  float room_price;
  guest_status guest_status;
  char guest_name[50];
  char guest_address[100];
  char guest_phone[20];
} hotel;

// Define the hotel database
hotel hotel_db[MAX_ROOMS];

// Initialize the hotel database
void init_hotel_db() {
  for (int i = 0; i < MAX_ROOMS; i++) {
    hotel_db[i].room_number = i + 1;
    hotel_db[i].room_type = SINGLE;
    hotel_db[i].room_price = 100.00;
    hotel_db[i].guest_status = CHECKED_OUT;
    strcpy(hotel_db[i].guest_name, "");
    strcpy(hotel_db[i].guest_address, "");
    strcpy(hotel_db[i].guest_phone, "");
  }
}

// Print the hotel database
void print_hotel_db() {
  printf("Room Number\tRoom Type\tRoom Price\tGuest Status\tGuest Name\tGuest Address\tGuest Phone\n");
  for (int i = 0; i < MAX_ROOMS; i++) {
    printf("%d\t\t", hotel_db[i].room_number);
    switch (hotel_db[i].room_type) {
      case SINGLE:
        printf("Single\t\t");
        break;
      case DOUBLE:
        printf("Double\t\t");
        break;
      case SUITE:
        printf("Suite\t\t");
        break;
    }
    printf("%.2f\t\t", hotel_db[i].room_price);
    switch (hotel_db[i].guest_status) {
      case CHECKED_IN:
        printf("Checked In\t");
        break;
      case CHECKED_OUT:
        printf("Checked Out\t");
        break;
    }
    printf("%s\t\t", hotel_db[i].guest_name);
    printf("%s\t\t", hotel_db[i].guest_address);
    printf("%s\n", hotel_db[i].guest_phone);
  }
}

// Check in a guest
void check_in_guest() {
  int room_number;
  char guest_name[50];
  char guest_address[100];
  char guest_phone[20];
  float room_price;

  printf("Enter the room number: ");
  scanf("%d", &room_number);

  printf("Enter the guest name: ");
  scanf("%s", guest_name);

  printf("Enter the guest address: ");
  scanf("%s", guest_address);

  printf("Enter the guest phone number: ");
  scanf("%s", guest_phone);

  // Get the room price
  room_price = hotel_db[room_number - 1].room_price;

  // Check if the room is available
  if (hotel_db[room_number - 1].guest_status == CHECKED_OUT) {
    // Check in the guest
    hotel_db[room_number - 1].guest_status = CHECKED_IN;
    strcpy(hotel_db[room_number - 1].guest_name, guest_name);
    strcpy(hotel_db[room_number - 1].guest_address, guest_address);
    strcpy(hotel_db[room_number - 1].guest_phone, guest_phone);

    // Print a confirmation message
    printf("Guest checked in successfully!\n");
  } else {
    // Print an error message
    printf("Room is not available!\n");
  }
}

// Check out a guest
void check_out_guest() {
  int room_number;

  printf("Enter the room number: ");
  scanf("%d", &room_number);

  // Check if the guest is checked in
  if (hotel_db[room_number - 1].guest_status == CHECKED_IN) {
    // Check out the guest
    hotel_db[room_number - 1].guest_status = CHECKED_OUT;
    strcpy(hotel_db[room_number - 1].guest_name, "");
    strcpy(hotel_db[room_number - 1].guest_address, "");
    strcpy(hotel_db[room_number - 1].guest_phone, "");

    // Print a confirmation message
    printf("Guest checked out successfully!\n");
  } else {
    // Print an error message
    printf("Guest is not checked in!\n");
  }
}

// Main function
int main() {
  // Initialize the hotel database
  init_hotel_db();

  // Print the hotel database
  print_hotel_db();

  // Check in a guest
  check_in_guest();

  // Print the hotel database
  print_hotel_db();

  // Check out a guest
  check_out_guest();

  // Print the hotel database
  print_hotel_db();

  return 0;
}