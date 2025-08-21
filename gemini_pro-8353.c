//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// cyberpunk style text
#define CYBERPUNK_TEXT "\033[38;5;82m"

// hotel data
typedef struct hotel_data {
  char name[50];
  int num_rooms;
  int num_occupied;
  int num_available;
} hotel_data;

// room data
typedef struct room_data {
  int room_number;
  int occupied;
  char guest_name[50];
} room_data;

// function to print the hotel data
void print_hotel_data(hotel_data *hotel) {
  printf(CYBERPUNK_TEXT "\nHOTEL DATA\n");
  printf("Name: %s\n", hotel->name);
  printf("Number of rooms: %d\n", hotel->num_rooms);
  printf("Number of occupied rooms: %d\n", hotel->num_occupied);
  printf("Number of available rooms: %d\n\n", hotel->num_available);
}

// function to print the room data
void print_room_data(room_data *room) {
  printf(CYBERPUNK_TEXT "\nROOM DATA\n");
  printf("Room number: %d\n", room->room_number);
  printf("Occupied: %s\n", room->occupied ? "yes" : "no");
  printf("Guest name: %s\n\n", room->guest_name);
}

// main function
int main() {
  // create a hotel
  hotel_data hotel = {
    .name = "The Neon Lotus",
    .num_rooms = 100,
    .num_occupied = 50,
    .num_available = 50
  };

  // create a room
  room_data room = {
    .room_number = 101,
    .occupied = 1,
    .guest_name = "Neo"
  };

  // print the hotel data
  print_hotel_data(&hotel);

  // print the room data
  print_room_data(&room);

  return 0;
}