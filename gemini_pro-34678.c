//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 1000

// Define the structure of a room
typedef struct {
  int room_number;
  int capacity;
  int price;
  int is_occupied;
} Room;

// Define the structure of a guest
typedef struct {
  int guest_id;
  char *name;
  char *email;
  char *phone_number;
  int room_number;
  int check_in_date;
  int check_out_date;
} Guest;

// Declare the array of rooms
Room rooms[MAX_ROOMS];

// Declare the array of guests
Guest guests[MAX_GUESTS];

// Declare the number of rooms and guests
int num_rooms = 0;
int num_guests = 0;

// Function to add a room
void add_room(int room_number, int capacity, int price) {
  // Check if the room number is valid
  if (room_number < 1 || room_number > MAX_ROOMS) {
    printf("Invalid room number: %d\n", room_number);
    return;
  }

  // Check if the capacity is valid
  if (capacity < 1 || capacity > 10) {
    printf("Invalid capacity: %d\n", capacity);
    return;
  }

  // Check if the price is valid
  if (price < 0) {
    printf("Invalid price: %d\n", price);
    return;
  }

  // Add the room to the array of rooms
  rooms[num_rooms].room_number = room_number;
  rooms[num_rooms].capacity = capacity;
  rooms[num_rooms].price = price;
  rooms[num_rooms].is_occupied = 0;

  // Increment the number of rooms
  num_rooms++;
}

// Function to add a guest
void add_guest(int guest_id, char *name, char *email, char *phone_number, int room_number, int check_in_date, int check_out_date) {
  // Check if the guest ID is valid
  if (guest_id < 1 || guest_id > MAX_GUESTS) {
    printf("Invalid guest ID: %d\n", guest_id);
    return;
  }

  // Check if the name is valid
  if (name == NULL || strlen(name) == 0) {
    printf("Invalid name: %s\n", name);
    return;
  }

  // Check if the email is valid
  if (email == NULL || strlen(email) == 0) {
    printf("Invalid email: %s\n", email);
    return;
  }

  // Check if the phone number is valid
  if (phone_number == NULL || strlen(phone_number) == 0) {
    printf("Invalid phone number: %s\n", phone_number);
    return;
  }

  // Check if the room number is valid
  if (room_number < 1 || room_number > MAX_ROOMS) {
    printf("Invalid room number: %d\n", room_number);
    return;
  }

  // Check if the check-in date is valid
  if (check_in_date < 0) {
    printf("Invalid check-in date: %d\n", check_in_date);
    return;
  }

  // Check if the check-out date is valid
  if (check_out_date < 0) {
    printf("Invalid check-out date: %d\n", check_out_date);
    return;
  }

  // Check if the room is available
  if (rooms[room_number - 1].is_occupied == 1) {
    printf("Room %d is not available\n", room_number);
    return;
  }

  // Add the guest to the array of guests
  guests[num_guests].guest_id = guest_id;
  guests[num_guests].name = strdup(name);
  guests[num_guests].email = strdup(email);
  guests[num_guests].phone_number = strdup(phone_number);
  guests[num_guests].room_number = room_number;
  guests[num_guests].check_in_date = check_in_date;
  guests[num_guests].check_out_date = check_out_date;

  // Increment the number of guests
  num_guests++;

  // Occupy the room
  rooms[room_number - 1].is_occupied = 1;
}

// Function to remove a guest
void remove_guest(int guest_id) {
  // Find the guest by their ID
  int i;
  for (i = 0; i < num_guests; i++) {
    if (guests[i].guest_id == guest_id) {
      break;
    }
  }

  // Check if the guest was found
  if (i == num_guests) {
    printf("Guest not found: %d\n", guest_id);
    return;
  }

  // Free the guest's memory
  free(guests[i].name);
  free(guests[i].email);
  free(guests[i].phone_number);

  // Remove the guest from the array of guests
  for (int j = i + 1; j < num_guests; j++) {
    guests[j - 1] = guests[j];
  }

  // Decrement the number of guests
  num_guests--;

  // Unoccupy the room
  rooms[guests[i].room_number - 1].is_occupied = 0;
}

// Function to print the list of rooms
void print_rooms() {
  printf("Rooms:\n");
  for (int i = 0; i < num_rooms; i++) {
    printf("  Room %d: %d guests, $%d/night\n", rooms[i].room_number, rooms[i].capacity, rooms[i].price);
  }
}

// Function to print the list of guests
void print_guests() {
  printf("Guests:\n");
  for (int i = 0; i < num_guests; i++) {
    printf("  Guest %d: %s, %s, %s, Room %d, %d-%d\n", guests[i].guest_id, guests[i].name, guests[i].email, guests[i].phone_number, guests[i].room_number, guests[i].check_in_date, guests[i].check_out_date);
  }
}

// Main function
int main() {
  // Add some rooms to the hotel
  add_room(1, 2, 100);
  add_room(2, 4, 150);
  add_room(3, 6, 200);

  // Add some guests to the hotel
  add_guest(1, "John Smith", "john.smith@example.com", "555-1212", 1, 20230301, 20230303);
  add_guest(2, "Jane Doe", "jane.doe@example.com", "555-1213", 2, 20230302, 20230304);
  add_guest(3, "Bill Jones", "bill.jones@example.com", "555-1214", 3, 20230303, 20230305);

  // Print the list of rooms
  print_rooms();

  // Print the list of guests
  print_guests();

  // Remove a guest from the hotel
  remove_guest(2);

  // Print the list of guests again
  print_guests();

  return 0;
}