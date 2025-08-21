//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 200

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

// Define the room data structure
struct room {
  int room_number;
  enum room_type type;
  float price;
  enum guest_status status;
};

// Define the guest data structure
struct guest {
  char name[50];
  char address[100];
  char phone[20];
  char email[50];
  enum guest_status status;
};

// Define the hotel data structure
struct hotel {
  struct room rooms[MAX_ROOMS];
  struct guest guests[MAX_GUESTS];
  int num_rooms;
  int num_guests;
};

// Function to initialize the hotel data structure
void initialize_hotel(struct hotel *hotel) {
  // Initialize the rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    hotel->rooms[i].room_number = i + 1;
    hotel->rooms[i].type = STANDARD;
    hotel->rooms[i].price = 100.0f;
    hotel->rooms[i].status = CHECKED_OUT;
  }

  // Initialize the guests
  for (int i = 0; i < MAX_GUESTS; i++) {
    hotel->guests[i].status = CHECKED_OUT;
  }

  // Set the number of rooms and guests to 0
  hotel->num_rooms = 0;
  hotel->num_guests = 0;
}

// Function to add a room to the hotel
void add_room(struct hotel *hotel, enum room_type type, float price) {
  // Check if the hotel is full
  if (hotel->num_rooms == MAX_ROOMS) {
    printf("Hotel is full. Cannot add any more rooms.\n");
    return;
  }

  // Add the room to the hotel
  hotel->rooms[hotel->num_rooms].type = type;
  hotel->rooms[hotel->num_rooms].price = price;
  hotel->rooms[hotel->num_rooms].status = CHECKED_OUT;
  hotel->num_rooms++;
}

// Function to add a guest to the hotel
void add_guest(struct hotel *hotel, char *name, char *address, char *phone, char *email) {
  // Check if the hotel is full
  if (hotel->num_guests == MAX_GUESTS) {
    printf("Hotel is full. Cannot add any more guests.\n");
    return;
  }

  // Add the guest to the hotel
  strcpy(hotel->guests[hotel->num_guests].name, name);
  strcpy(hotel->guests[hotel->num_guests].address, address);
  strcpy(hotel->guests[hotel->num_guests].phone, phone);
  strcpy(hotel->guests[hotel->num_guests].email, email);
  hotel->guests[hotel->num_guests].status = CHECKED_IN;
  hotel->num_guests++;
}

// Function to check in a guest
void check_in_guest(struct hotel *hotel, int room_number, char *name) {
  // Find the room
  struct room *room = NULL;
  for (int i = 0; i < hotel->num_rooms; i++) {
    if (hotel->rooms[i].room_number == room_number) {
      room = &hotel->rooms[i];
      break;
    }
  }

  // Check if the room is available
  if (room == NULL || room->status != CHECKED_OUT) {
    printf("Room %d is not available.\n", room_number);
    return;
  }

  // Find the guest
  struct guest *guest = NULL;
  for (int i = 0; i < hotel->num_guests; i++) {
    if (strcmp(hotel->guests[i].name, name) == 0) {
      guest = &hotel->guests[i];
      break;
    }
  }

  // Check if the guest is already checked in
  if (guest == NULL || guest->status != CHECKED_OUT) {
    printf("Guest %s is not registered or is already checked in.\n", name);
    return;
  }

  // Check in the guest
  room->status = CHECKED_IN;
  guest->status = CHECKED_IN;
}

// Function to check out a guest
void check_out_guest(struct hotel *hotel, int room_number, char *name) {
  // Find the room
  struct room *room = NULL;
  for (int i = 0; i < hotel->num_rooms; i++) {
    if (hotel->rooms[i].room_number == room_number) {
      room = &hotel->rooms[i];
      break;
    }
  }

  // Check if the room is occupied
  if (room == NULL || room->status != CHECKED_IN) {
    printf("Room %d is not occupied.\n", room_number);
    return;
  }

  // Find the guest
  struct guest *guest = NULL;
  for (int i = 0; i < hotel->num_guests; i++) {
    if (strcmp(hotel->guests[i].name, name) == 0) {
      guest = &hotel->guests[i];
      break;
    }
  }

  // Check if the guest is already checked out
  if (guest == NULL || guest->status != CHECKED_IN) {
    printf("Guest %s is not registered or is already checked out.\n", name);
    return;
  }

  // Check out the guest
  room->status = CHECKED_OUT;
  guest->status = CHECKED_OUT;
}

// Function to print the hotel data
void print_hotel(struct hotel *hotel) {
  // Print the rooms
  printf("Rooms:\n");
  for (int i = 0; i < hotel->num_rooms; i++) {
    printf("  Room %d: %s, $%.2f, %s\n",
      hotel->rooms[i].room_number,
      hotel->rooms[i].type == STANDARD ? "Standard" : hotel->rooms[i].type == DELUXE ? "Deluxe" : "Suite",
      hotel->rooms[i].price,
      hotel->rooms[i].status == CHECKED_IN ? "Checked In" : "Checked Out");
  }

  // Print the guests
  printf("\nGuests:\n");
  for (int i = 0; i < hotel->num_guests; i++) {
    printf("  %s, %s, %s, %s, %s\n",
      hotel->guests[i].name,
      hotel->guests[i].address,
      hotel->guests[i].phone,
      hotel->guests[i].email,
      hotel->guests[i].status == CHECKED_IN ? "Checked In" : "Checked Out");
  }
}

// Main function
int main() {
  // Initialize the hotel
  struct hotel hotel;
  initialize_hotel(&hotel);

  // Add some rooms to the hotel
  add_room(&hotel, STANDARD, 100.0f);
  add_room(&hotel, DELUXE, 150.0f);
  add_room(&hotel, SUITE, 200.0f);

  // Add some guests to the hotel
  add_guest(&hotel, "John Doe", "123 Main Street", "555-1212", "john.doe@example.com");
  add_guest(&hotel, "Jane Doe", "456 Elm Street", "555-1213", "jane.doe@example.com");

  // Check in a guest
  check_in_guest(&hotel, 1, "John Doe");

  // Check out a guest
  check_out_guest(&hotel, 1, "John Doe");

  // Print the hotel data
  print_hotel(&hotel);

  return 0;
}