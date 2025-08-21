//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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
  CHECK_IN,
  CHECK_OUT,
  NO_SHOW
} guest_status;

// Define the hotel structure
typedef struct {
  int room_number;
  room_type type;
  int price;
  int availability;
} room;

// Define the guest structure
typedef struct {
  int guest_id;
  char name[50];
  char address[100];
  char phone[20];
  guest_status status;
  room *room;
} guest;

// Define the hotel management system
typedef struct {
  room rooms[MAX_ROOMS];
  guest guests[MAX_GUESTS];
  int num_rooms;
  int num_guests;
} hotel;

// Initialize the hotel management system
hotel init_hotel() {
  hotel h;
  h.num_rooms = 0;
  h.num_guests = 0;
  return h;
}

// Add a room to the hotel management system
void add_room(hotel *h, room r) {
  h->rooms[h->num_rooms++] = r;
}

// Add a guest to the hotel management system
void add_guest(hotel *h, guest g) {
  h->guests[h->num_guests++] = g;
}

// Check in a guest
void check_in(hotel *h, guest *g) {
  g->status = CHECK_IN;
  g->room->availability = 0;
}

// Check out a guest
void check_out(hotel *h, guest *g) {
  g->status = CHECK_OUT;
  g->room->availability = 1;
}

// Print the hotel management system
void print_hotel(hotel h) {
  printf("Rooms:\n");
  for (int i = 0; i < h.num_rooms; i++) {
    printf("Room %d: type %d, price %d, availability %d\n",
      h.rooms[i].room_number, h.rooms[i].type, h.rooms[i].price, h.rooms[i].availability);
  }
  printf("Guests:\n");
  for (int i = 0; i < h.num_guests; i++) {
    printf("Guest %d: name %s, address %s, phone %s, status %d, room %d\n",
      h.guests[i].guest_id, h.guests[i].name, h.guests[i].address, h.guests[i].phone, h.guests[i].status, h.guests[i].room->room_number);
  }
}

// Main function
int main() {
  // Initialize the hotel management system
  hotel h = init_hotel();

  // Add some rooms to the hotel management system
  room r1 = {1, STANDARD, 100, 1};
  add_room(&h, r1);
  room r2 = {2, DELUXE, 150, 1};
  add_room(&h, r2);
  room r3 = {3, SUITE, 200, 1};
  add_room(&h, r3);

  // Add some guests to the hotel management system
  guest g1 = {1, "John Doe", "123 Main Street", "555-1212", CHECK_IN, &r1};
  add_guest(&h, g1);
  guest g2 = {2, "Jane Doe", "456 Elm Street", "555-1213", CHECK_IN, &r2};
  add_guest(&h, g2);
  guest g3 = {3, "John Smith", "789 Oak Street", "555-1214", CHECK_OUT, &r3};
  add_guest(&h, g3);

  // Print the hotel management system
  print_hotel(h);

  return 0;
}