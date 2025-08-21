//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: authentic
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
  CHECK_IN,
  CHECK_OUT
} guest_status;

// Define the room struct
typedef struct {
  int room_number;
  room_type type;
  int price;
  int availability;
} room;

// Define the guest struct
typedef struct {
  int guest_id;
  char name[50];
  char address[100];
  char phone[20];
  room_type room_type;
  guest_status status;
  int check_in_date;
  int check_out_date;
} guest;

// Define the hotel struct
typedef struct {
  room rooms[MAX_ROOMS];
  guest guests[MAX_GUESTS];
  int num_rooms;
  int num_guests;
} hotel;

// Initialize the hotel
hotel hotel_init() {
  hotel h;
  h.num_rooms = 0;
  h.num_guests = 0;
  return h;
}

// Add a room to the hotel
void hotel_add_room(hotel *h, room r) {
  h->rooms[h->num_rooms++] = r;
}

// Add a guest to the hotel
void hotel_add_guest(hotel *h, guest g) {
  h->guests[h->num_guests++] = g;
}

// Find a room by room number
room *hotel_find_room(hotel *h, int room_number) {
  for (int i = 0; i < h->num_rooms; i++) {
    if (h->rooms[i].room_number == room_number) {
      return &h->rooms[i];
    }
  }
  return NULL;
}

// Find a guest by guest ID
guest *hotel_find_guest(hotel *h, int guest_id) {
  for (int i = 0; i < h->num_guests; i++) {
    if (h->guests[i].guest_id == guest_id) {
      return &h->guests[i];
    }
  }
  return NULL;
}

// Check in a guest
void hotel_check_in(hotel *h, guest *g) {
  room *r = hotel_find_room(h, g->room_type);
  if (r->availability == 0) {
    printf("Sorry, the room is not available.\n");
    return;
  }
  r->availability = 0;
  g->status = CHECK_IN;
}

// Check out a guest
void hotel_check_out(hotel *h, guest *g) {
  room *r = hotel_find_room(h, g->room_type);
  r->availability = 1;
  g->status = CHECK_OUT;
}

// Print the hotel information
void hotel_print(hotel *h) {
  printf("Hotel Information:\n");
  printf("Number of rooms: %d\n", h->num_rooms);
  printf("Number of guests: %d\n", h->num_guests);
  for (int i = 0; i < h->num_rooms; i++) {
    printf("Room %d:\n", h->rooms[i].room_number);
    printf("Type: %d\n", h->rooms[i].type);
    printf("Price: %d\n", h->rooms[i].price);
    printf("Availability: %d\n", h->rooms[i].availability);
  }
  for (int i = 0; i < h->num_guests; i++) {
    printf("Guest %d:\n", h->guests[i].guest_id);
    printf("Name: %s\n", h->guests[i].name);
    printf("Address: %s\n", h->guests[i].address);
    printf("Phone: %s\n", h->guests[i].phone);
    printf("Room type: %d\n", h->guests[i].room_type);
    printf("Status: %d\n", h->guests[i].status);
    printf("Check-in date: %d\n", h->guests[i].check_in_date);
    printf("Check-out date: %d\n", h->guests[i].check_out_date);
  }
}

// Main function
int main() {
  // Initialize the hotel
  hotel h = hotel_init();

  // Add some rooms to the hotel
  room r1 = {101, STANDARD, 100, 1};
  room r2 = {102, DELUXE, 150, 1};
  room r3 = {103, SUITE, 200, 1};
  hotel_add_room(&h, r1);
  hotel_add_room(&h, r2);
  hotel_add_room(&h, r3);

  // Add some guests to the hotel
  guest g1 = {1, "John Smith", "123 Main Street", "555-1212", STANDARD, CHECK_IN, 20230301, 20230305};
  guest g2 = {2, "Jane Doe", "456 Elm Street", "555-1213", DELUXE, CHECK_IN, 20230302, 20230306};
  hotel_add_guest(&h, g1);
  hotel_add_guest(&h, g2);

  // Check in a guest
  hotel_check_in(&h, &g1);

  // Check out a guest
  hotel_check_out(&h, &g2);

  // Print the hotel information
  hotel_print(&h);

  return 0;
}