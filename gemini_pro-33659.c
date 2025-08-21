//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 100

// Define the room types
enum room_type {
  SINGLE,
  DOUBLE,
  SUITE
};

// Define the guest status
enum guest_status {
  CHECKED_IN,
  CHECKED_OUT
};

// Define the room structure
typedef struct room {
  int room_number;
  enum room_type type;
  float price;
  enum guest_status status;
} room;

// Define the guest structure
typedef struct guest {
  int guest_id;
  char name[50];
  char address[100];
  char phone[20];
  char email[50];
  enum guest_status status;
} guest;

// Define the hotel structure
typedef struct hotel {
  room rooms[MAX_ROOMS];
  guest guests[MAX_GUESTS];
  int num_rooms;
  int num_guests;
} hotel;

// Initialize the hotel
hotel initialize_hotel() {
  hotel h;
  h.num_rooms = 0;
  h.num_guests = 0;
  return h;
}

// Add a room to the hotel
void add_room(hotel *h, int room_number, enum room_type type, float price) {
  h->rooms[h->num_rooms].room_number = room_number;
  h->rooms[h->num_rooms].type = type;
  h->rooms[h->num_rooms].price = price;
  h->rooms[h->num_rooms].status = CHECKED_OUT;
  h->num_rooms++;
}

// Add a guest to the hotel
void add_guest(hotel *h, int guest_id, char *name, char *address, char *phone, char *email) {
  h->guests[h->num_guests].guest_id = guest_id;
  strcpy(h->guests[h->num_guests].name, name);
  strcpy(h->guests[h->num_guests].address, address);
  strcpy(h->guests[h->num_guests].phone, phone);
  strcpy(h->guests[h->num_guests].email, email);
  h->guests[h->num_guests].status = CHECKED_OUT;
  h->num_guests++;
}

// Check in a guest
void check_in_guest(hotel *h, int guest_id, int room_number) {
  int i, j;
  // Find the guest
  for (i = 0; i < h->num_guests; i++) {
    if (h->guests[i].guest_id == guest_id) {
      break;
    }
  }
  // Find the room
  for (j = 0; j < h->num_rooms; j++) {
    if (h->rooms[j].room_number == room_number) {
      break;
    }
  }
  // Check in the guest
  h->guests[i].status = CHECKED_IN;
  h->rooms[j].status = CHECKED_IN;
}

// Check out a guest
void check_out_guest(hotel *h, int guest_id) {
  int i;
  // Find the guest
  for (i = 0; i < h->num_guests; i++) {
    if (h->guests[i].guest_id == guest_id) {
      break;
    }
  }
  // Check out the guest
  h->guests[i].status = CHECKED_OUT;
  h->rooms[i].status = CHECKED_OUT;
}

// Print the hotel information
void print_hotel_info(hotel *h) {
  int i;
  printf("Rooms:\n");
  for (i = 0; i < h->num_rooms; i++) {
    printf("  Room %d: type %d, price %.2f, status %d\n",
           h->rooms[i].room_number,
           h->rooms[i].type,
           h->rooms[i].price,
           h->rooms[i].status);
  }
  printf("Guests:\n");
  for (i = 0; i < h->num_guests; i++) {
    printf("  Guest %d: name %s, address %s, phone %s, email %s, status %d\n",
           h->guests[i].guest_id,
           h->guests[i].name,
           h->guests[i].address,
           h->guests[i].phone,
           h->guests[i].email,
           h->guests[i].status);
  }
}

// Main function
int main() {
  // Initialize the hotel
  hotel h = initialize_hotel();

  // Add some rooms to the hotel
  add_room(&h, 1, SINGLE, 100.00);
  add_room(&h, 2, DOUBLE, 150.00);
  add_room(&h, 3, SUITE, 200.00);

  // Add some guests to the hotel
  add_guest(&h, 1, "John Doe", "123 Main Street", "555-1212", "john.doe@example.com");
  add_guest(&h, 2, "Jane Doe", "456 Elm Street", "555-1213", "jane.doe@example.com");
  add_guest(&h, 3, "John Smith", "789 Oak Street", "555-1214", "john.smith@example.com");

  // Check in a guest
  check_in_guest(&h, 1, 1);

  // Check out a guest
  check_out_guest(&h, 2);

  // Print the hotel information
  print_hotel_info(&h);

  return 0;
}