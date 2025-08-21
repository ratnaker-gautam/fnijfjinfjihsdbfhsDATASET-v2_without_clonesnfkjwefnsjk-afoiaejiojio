//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms in the hotel
#define MAX_ROOMS 100

// Define the data structure for a room
typedef struct {
  int room_number;
  char room_type;
  double price;
  int is_occupied;
} room_t;

// Define the data structure for the hotel
typedef struct {
  room_t rooms[MAX_ROOMS];
  int num_rooms;
} hotel_t;

// Function to initialize the hotel
void initialize_hotel(hotel_t *hotel) {
  for (int i = 0; i < MAX_ROOMS; i++) {
    hotel->rooms[i].room_number = i + 1;
    hotel->rooms[i].room_type = 'S';
    hotel->rooms[i].price = 100.0;
    hotel->rooms[i].is_occupied = 0;
  }
  hotel->num_rooms = MAX_ROOMS;
}

// Function to display the hotel's rooms
void display_rooms(hotel_t *hotel) {
  printf("Room Number\tRoom Type\tPrice\tOccupied\n");
  for (int i = 0; i < hotel->num_rooms; i++) {
    printf("%d\t\t%c\t\t%.2f\t%d\n",
      hotel->rooms[i].room_number,
      hotel->rooms[i].room_type,
      hotel->rooms[i].price,
      hotel->rooms[i].is_occupied);
  }
}

// Function to check if a room is available
int is_room_available(hotel_t *hotel, int room_number) {
  return hotel->rooms[room_number - 1].is_occupied == 0;
}

// Function to book a room
void book_room(hotel_t *hotel, int room_number) {
  hotel->rooms[room_number - 1].is_occupied = 1;
}

// Function to check out a room
void check_out_room(hotel_t *hotel, int room_number) {
  hotel->rooms[room_number - 1].is_occupied = 0;
}

// Function to get the total revenue of the hotel
double get_total_revenue(hotel_t *hotel) {
  double total_revenue = 0.0;
  for (int i = 0; i < hotel->num_rooms; i++) {
    if (hotel->rooms[i].is_occupied) {
      total_revenue += hotel->rooms[i].price;
    }
  }
  return total_revenue;
}

int main() {
  // Initialize the hotel
  hotel_t hotel;
  initialize_hotel(&hotel);

  // Display the hotel's rooms
  display_rooms(&hotel);

  // Check if a room is available
  int room_number = 10;
  if (is_room_available(&hotel, room_number)) {
    printf("Room %d is available.\n", room_number);
  } else {
    printf("Room %d is not available.\n", room_number);
  }

  // Book a room
  book_room(&hotel, room_number);

  // Check out a room
  check_out_room(&hotel, room_number);

  // Get the total revenue of the hotel
  double total_revenue = get_total_revenue(&hotel);
  printf("The total revenue of the hotel is %.2f.\n", total_revenue);

  return 0;
}