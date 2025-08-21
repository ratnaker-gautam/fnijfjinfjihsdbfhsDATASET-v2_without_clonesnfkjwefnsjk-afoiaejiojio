//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 1000

// Room data structure
typedef struct room {
  int number;
  int capacity;
  int occupied;
  char *guest_name;
} room_t;

// Guest data structure
typedef struct guest {
  int id;
  char *name;
  char *address;
  char *phone_number;
  int room_number;
} guest_t;

// Hotel data structure
typedef struct hotel {
  room_t rooms[MAX_ROOMS];
  guest_t guests[MAX_GUESTS];
  int num_rooms;
  int num_guests;
} hotel_t;

// Function to create a new hotel
hotel_t *create_hotel() {
  hotel_t *hotel = malloc(sizeof(hotel_t));
  if (hotel == NULL) {
    return NULL;
  }

  hotel->num_rooms = 0;
  hotel->num_guests = 0;

  return hotel;
}

// Function to add a new room to a hotel
int add_room(hotel_t *hotel, int number, int capacity) {
  if (hotel->num_rooms >= MAX_ROOMS) {
    return -1;
  }

  room_t *room = &hotel->rooms[hotel->num_rooms];
  room->number = number;
  room->capacity = capacity;
  room->occupied = 0;
  room->guest_name = NULL;

  hotel->num_rooms++;

  return 0;
}

// Function to add a new guest to a hotel
int add_guest(hotel_t *hotel, int id, char *name, char *address, char *phone_number, int room_number) {
  if (hotel->num_guests >= MAX_GUESTS) {
    return -1;
  }

  guest_t *guest = &hotel->guests[hotel->num_guests];
  guest->id = id;
  guest->name = strdup(name);
  guest->address = strdup(address);
  guest->phone_number = strdup(phone_number);
  guest->room_number = room_number;

  hotel->num_guests++;

  return 0;
}

// Function to check in a guest
int check_in(hotel_t *hotel, int room_number, char *guest_name) {
  room_t *room = &hotel->rooms[room_number - 1];
  if (room->occupied) {
    return -1;
  }

  room->occupied = 1;
  room->guest_name = strdup(guest_name);

  return 0;
}

// Function to check out a guest
int check_out(hotel_t *hotel, int room_number) {
  room_t *room = &hotel->rooms[room_number - 1];
  if (!room->occupied) {
    return -1;
  }

  room->occupied = 0;
  free(room->guest_name);
  room->guest_name = NULL;

  return 0;
}

// Function to print the hotel's information
void print_hotel(hotel_t *hotel) {
  printf("Hotel Information\n");
  printf("------------------\n");
  printf("Number of Rooms: %d\n", hotel->num_rooms);
  printf("Number of Guests: %d\n", hotel->num_guests);

  for (int i = 0; i < hotel->num_rooms; i++) {
    room_t *room = &hotel->rooms[i];
    printf("Room Number: %d\n", room->number);
    printf("Capacity: %d\n", room->capacity);
    printf("Occupied: %d\n", room->occupied);
    if (room->occupied) {
      printf("Guest Name: %s\n", room->guest_name);
    }
    printf("\n");
  }

  for (int i = 0; i < hotel->num_guests; i++) {
    guest_t *guest = &hotel->guests[i];
    printf("Guest ID: %d\n", guest->id);
    printf("Name: %s\n", guest->name);
    printf("Address: %s\n", guest->address);
    printf("Phone Number: %s\n", guest->phone_number);
    printf("Room Number: %d\n", guest->room_number);
    printf("\n");
  }
}

// Function to free the memory allocated for a hotel
void free_hotel(hotel_t *hotel) {
  for (int i = 0; i < hotel->num_rooms; i++) {
    room_t *room = &hotel->rooms[i];
    free(room->guest_name);
  }

  for (int i = 0; i < hotel->num_guests; i++) {
    guest_t *guest = &hotel->guests[i];
    free(guest->name);
    free(guest->address);
    free(guest->phone_number);
  }

  free(hotel);
}

int main() {
  hotel_t *hotel = create_hotel();
  if (hotel == NULL) {
    return EXIT_FAILURE;
  }

  add_room(hotel, 101, 2);
  add_room(hotel, 102, 4);
  add_room(hotel, 103, 6);

  add_guest(hotel, 1, "John Doe", "123 Main Street", "555-1212", 101);
  add_guest(hotel, 2, "Jane Doe", "456 Elm Street", "555-1213", 102);
  add_guest(hotel, 3, "John Smith", "789 Oak Street", "555-1214", 103);

  check_in(hotel, 101, "John Doe");
  check_in(hotel, 102, "Jane Doe");
  check_in(hotel, 103, "John Smith");

  print_hotel(hotel);

  check_out(hotel, 101);
  check_out(hotel, 102);
  check_out(hotel, 103);

  free_hotel(hotel);

  return EXIT_SUCCESS;
}