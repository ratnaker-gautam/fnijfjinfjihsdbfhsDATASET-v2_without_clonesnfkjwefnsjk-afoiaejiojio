//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a room
struct Room {
  int room_number;
  char room_type[10];
  int room_status;
};

// Structure to represent a guest
struct Guest {
  char name[50];
  char address[100];
  int phone_number;
  int room_number;
};

// Structure to represent a hotel
struct Hotel {
  int hotel_id;
  char hotel_name[50];
  char hotel_location[100];
  struct Room rooms[100];
  struct Guest guests[100];
};

// Function to add a room
void add_room(struct Hotel *hotel, int room_number, char *room_type, int room_status) {
  int i;
  for (i = 0; i < 100; i++) {
    if (hotel->rooms[i].room_number == 0) {
      hotel->rooms[i].room_number = room_number;
      strcpy(hotel->rooms[i].room_type, room_type);
      hotel->rooms[i].room_status = room_status;
      break;
    }
  }
}

// Function to add a guest
void add_guest(struct Hotel *hotel, char *name, char *address, int phone_number, int room_number) {
  int i;
  for (i = 0; i < 100; i++) {
    if (hotel->guests[i].name[0] == '\0') {
      strcpy(hotel->guests[i].name, name);
      strcpy(hotel->guests[i].address, address);
      hotel->guests[i].phone_number = phone_number;
      hotel->guests[i].room_number = room_number;
      break;
    }
  }
}

// Function to display all guests in a room
void display_guests_in_room(struct Hotel *hotel, int room_number) {
  int i;
  for (i = 0; i < 100; i++) {
    if (hotel->guests[i].room_number == room_number) {
      printf("Guest %d: %s\n", i + 1, hotel->guests[i].name);
    }
  }
}

// Function to display all rooms in a hotel
void display_rooms_in_hotel(struct Hotel *hotel) {
  int i;
  for (i = 0; i < 100; i++) {
    if (hotel->rooms[i].room_number != 0) {
      printf("Room %d: %s\n", i + 1, hotel->rooms[i].room_type);
    }
  }
}

// Function to check if a room is available
int is_room_available(struct Hotel *hotel, int room_number) {
  int i;
  for (i = 0; i < 100; i++) {
    if (hotel->rooms[i].room_number == room_number) {
      if (hotel->rooms[i].room_status == 0) {
        return 1;
      } else {
        return 0;
      }
    }
  }
  return 0;
}

int main() {
  struct Hotel hotel;
  hotel.hotel_id = 12345;
  strcpy(hotel.hotel_name, "ABC Hotel");
  strcpy(hotel.hotel_location, "123 Main St, Anytown, USA");

  add_room(&hotel, 1, "Single", 1);
  add_room(&hotel, 2, "Double", 1);
  add_room(&hotel, 3, "Suite", 1);

  add_guest(&hotel, "John Doe", "123 Main St, Anytown, USA", 1234567890, 1);
  add_guest(&hotel, "Jane Doe", "456 Oak St, Anytown, USA", 9876543210, 2);
  add_guest(&hotel, "John Smith", "789 Maple St, Anytown, USA", 1234567890, 3);

  display_guests_in_room(&hotel, 1);
  display_rooms_in_hotel(&hotel);

  return 0;
}