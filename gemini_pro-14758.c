//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: careful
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

// Define the room struct
typedef struct {
  int room_number;
  room_type type;
  float price;
  guest_status status;
} room;

// Define the guest struct
typedef struct {
  int guest_id;
  char name[50];
  char address[100];
  char phone_number[20];
  char email[50];
  room *room;
} guest;

// Define the hotel struct
typedef struct {
  room rooms[MAX_ROOMS];
  guest guests[MAX_GUESTS];
  int num_rooms;
  int num_guests;
} hotel;

// Initialize the hotel
hotel init_hotel() {
  hotel h;
  h.num_rooms = 0;
  h.num_guests = 0;
  return h;
}

// Add a room to the hotel
void add_room(hotel *h, room r) {
  h->rooms[h->num_rooms++] = r;
}

// Add a guest to the hotel
void add_guest(hotel *h, guest g) {
  h->guests[h->num_guests++] = g;
}

// Find a room by room number
room *find_room_by_number(hotel *h, int room_number) {
  for (int i = 0; i < h->num_rooms; i++) {
    if (h->rooms[i].room_number == room_number) {
      return &h->rooms[i];
    }
  }
  return NULL;
}

// Find a guest by guest ID
guest *find_guest_by_id(hotel *h, int guest_id) {
  for (int i = 0; i < h->num_guests; i++) {
    if (h->guests[i].guest_id == guest_id) {
      return &h->guests[i];
    }
  }
  return NULL;
}

// Check in a guest
void check_in_guest(hotel *h, guest *g, room *r) {
  g->room = r;
  r->status = CHECKED_IN;
}

// Check out a guest
void check_out_guest(hotel *h, guest *g) {
  g->room->status = CHECKED_OUT;
  g->room = NULL;
}

// Print the hotel details
void print_hotel_details(hotel *h) {
  printf("Hotel Details:\n");
  printf("Number of Rooms: %d\n", h->num_rooms);
  printf("Number of Guests: %d\n", h->num_guests);
  for (int i = 0; i < h->num_rooms; i++) {
    printf("Room %d:\n", h->rooms[i].room_number);
    printf("Type: %s\n", h->rooms[i].type == STANDARD ? "Standard" : h->rooms[i].type == DELUXE ? "Deluxe" : "Suite");
    printf("Price: %.2f\n", h->rooms[i].price);
    printf("Status: %s\n", h->rooms[i].status == CHECKED_IN ? "Checked In" : "Checked Out");
  }
  for (int i = 0; i < h->num_guests; i++) {
    printf("Guest %d:\n", h->guests[i].guest_id);
    printf("Name: %s\n", h->guests[i].name);
    printf("Address: %s\n", h->guests[i].address);
    printf("Phone Number: %s\n", h->guests[i].phone_number);
    printf("Email: %s\n", h->guests[i].email);
    if (h->guests[i].room != NULL) {
      printf("Room Number: %d\n", h->guests[i].room->room_number);
    } else {
      printf("Room Number: Not Assigned\n");
    }
  }
}

int main() {
  // Initialize the hotel
  hotel h = init_hotel();

  // Add some rooms to the hotel
  room r1 = {101, STANDARD, 100.0, CHECKED_OUT};
  add_room(&h, r1);
  room r2 = {102, DELUXE, 150.0, CHECKED_IN};
  add_room(&h, r2);
  room r3 = {103, SUITE, 200.0, CHECKED_OUT};
  add_room(&h, r3);

  // Add some guests to the hotel
  guest g1 = {1, "John Doe", "123 Main Street", "555-123-4567", "john.doe@example.com"};
  add_guest(&h, g1);
  guest g2 = {2, "Jane Doe", "456 Elm Street", "555-234-5678", "jane.doe@example.com"};
  add_guest(&h, g2);
  guest g3 = {3, "John Smith", "789 Oak Street", "555-345-6789", "john.smith@example.com"};
  add_guest(&h, g3);

  // Check in a guest
  guest *g = find_guest_by_id(&h, 1);
  room *r = find_room_by_number(&h, 101);
  check_in_guest(&h, g, r);

  // Print the hotel details
  print_hotel_details(&h);

  return 0;
}