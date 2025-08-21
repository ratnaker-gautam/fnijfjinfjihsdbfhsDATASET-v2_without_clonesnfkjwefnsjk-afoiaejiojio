//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Romeo and Juliet hotel management system

// Define the hotel's data structures
typedef struct {
  char name[20];
  char address[50];
  int phone;
} Hotel;

typedef struct {
  int room_number;
  char room_type[20];
  int price;
  int availability;
} Room;

typedef struct {
  char name[20];
  char address[50];
  int phone;
  int nights;
  int room_number;
} Guest;

// Define the hotel's functions
void print_hotel(Hotel hotel);
void print_rooms(Room rooms[], int num_rooms);
void print_guests(Guest guests[], int num_guests);
void add_guest(Guest guests[], int *num_guests);
void remove_guest(Guest guests[], int *num_guests, int guest_id);
void book_room(Guest guests[], Room rooms[], int num_guests, int num_rooms);
void check_out(Guest guests[], Room rooms[], int num_guests, int num_rooms);

// Main function
int main() {
  // Create the hotel
  Hotel hotel;
  strcpy(hotel.name, "Romeo and Juliet");
  strcpy(hotel.address, "123 Main Street");
  hotel.phone = 555-1212;

  // Create the rooms
  Room rooms[] = {
    {101, "Standard", 100, 1},
    {102, "Deluxe", 150, 1},
    {103, "Suite", 200, 1},
  };
  int num_rooms = sizeof(rooms) / sizeof(Room);

  // Create the guests
  Guest guests[] = {
    {"Romeo Montague", "145 Capulet Street", 555-1111, 2, 101},
    {"Juliet Capulet", "167 Montague Street", 555-2222, 2, 102},
  };
  int num_guests = sizeof(guests) / sizeof(Guest);

  // Print the hotel's information
  print_hotel(hotel);

  // Print the rooms' information
  print_rooms(rooms, num_rooms);

  // Print the guests' information
  print_guests(guests, num_guests);

  // Add a new guest
  add_guest(guests, &num_guests);

  // Remove a guest
  remove_guest(guests, &num_guests, 1);

  // Book a room
  book_room(guests, rooms, num_guests, num_rooms);

  // Check out a guest
  check_out(guests, rooms, num_guests, num_rooms);

  return 0;
}

// Print the hotel's information
void print_hotel(Hotel hotel) {
  printf("Hotel: %s\n", hotel.name);
  printf("Address: %s\n", hotel.address);
  printf("Phone: %d\n", hotel.phone);
}

// Print the rooms' information
void print_rooms(Room rooms[], int num_rooms) {
  printf("Rooms:\n");
  for (int i = 0; i < num_rooms; i++) {
    printf("Room %d:\n", rooms[i].room_number);
    printf("Type: %s\n", rooms[i].room_type);
    printf("Price: %d\n", rooms[i].price);
    printf("Availability: %d\n", rooms[i].availability);
  }
}

// Print the guests' information
void print_guests(Guest guests[], int num_guests) {
  printf("Guests:\n");
  for (int i = 0; i < num_guests; i++) {
    printf("Guest %d:\n", i + 1);
    printf("Name: %s\n", guests[i].name);
    printf("Address: %s\n", guests[i].address);
    printf("Phone: %d\n", guests[i].phone);
    printf("Nights: %d\n", guests[i].nights);
    printf("Room Number: %d\n", guests[i].room_number);
  }
}

// Add a new guest
void add_guest(Guest guests[], int *num_guests) {
  printf("Enter the guest's name: ");
  scanf("%s", guests[*num_guests].name);
  printf("Enter the guest's address: ");
  scanf("%s", guests[*num_guests].address);
  printf("Enter the guest's phone number: ");
  scanf("%d", &guests[*num_guests].phone);
  printf("Enter the number of nights the guest will be staying: ");
  scanf("%d", &guests[*num_guests].nights);
  printf("Enter the guest's room number: ");
  scanf("%d", &guests[*num_guests].room_number);

  (*num_guests)++;
}

// Remove a guest
void remove_guest(Guest guests[], int *num_guests, int guest_id) {
  for (int i = guest_id - 1; i < *num_guests - 1; i++) {
    guests[i] = guests[i + 1];
  }

  (*num_guests)--;
}

// Book a room
void book_room(Guest guests[], Room rooms[], int num_guests, int num_rooms) {
  int guest_id;
  int room_number;

  printf("Enter the guest's ID: ");
  scanf("%d", &guest_id);

  printf("Enter the room number: ");
  scanf("%d", &room_number);

  for (int i = 0; i < num_rooms; i++) {
    if (rooms[i].room_number == room_number && rooms[i].availability == 1) {
      guests[guest_id - 1].room_number = room_number;
      rooms[i].availability = 0;
      break;
    }
  }
}

// Check out a guest
void check_out(Guest guests[], Room rooms[], int num_guests, int num_rooms) {
  int guest_id;

  printf("Enter the guest's ID: ");
  scanf("%d", &guest_id);

  for (int i = 0; i < num_rooms; i++) {
    if (rooms[i].room_number == guests[guest_id - 1].room_number) {
      rooms[i].availability = 1;
      break;
    }
  }

  remove_guest(guests, &num_guests, guest_id);
}