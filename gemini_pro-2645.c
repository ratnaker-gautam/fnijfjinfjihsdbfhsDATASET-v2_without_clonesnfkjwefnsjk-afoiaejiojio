//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: Linus Torvalds
// Linus Torvalds style C Hotel Management System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of guests and rooms
#define MAX_GUESTS 100
#define MAX_ROOMS 100

// Define the guest structure
typedef struct {
  char name[50];
  char address[100];
  char phone[20];
  char email[50];
  int room_number;
  int check_in_date;
  int check_out_date;
  int num_days;
  float total_cost;
} guest;

// Define the room structure
typedef struct {
  int room_number;
  char type[20];
  int capacity;
  float price;
} room;

// Declare the global variables
guest guests[MAX_GUESTS];
room rooms[MAX_ROOMS];
int num_guests = 0;
int num_rooms = 0;

// Function to add a guest
void add_guest(guest g) {
  // Check if the guest list is full
  if (num_guests >= MAX_GUESTS) {
    printf("Guest list is full!\n");
    return;
  }

  // Add the guest to the list
  guests[num_guests] = g;
  num_guests++;
}

// Function to add a room
void add_room(room r) {
  // Check if the room list is full
  if (num_rooms >= MAX_ROOMS) {
    printf("Room list is full!\n");
    return;
  }

  // Add the room to the list
  rooms[num_rooms] = r;
  num_rooms++;
}

// Function to print the guest list
void print_guest_list() {
  printf("Guest List:\n");
  for (int i = 0; i < num_guests; i++) {
    printf("%d. %s\n", i + 1, guests[i].name);
  }
}

// Function to print the room list
void print_room_list() {
  printf("Room List:\n");
  for (int i = 0; i < num_rooms; i++) {
    printf("%d. %s\n", i + 1, rooms[i].type);
  }
}

// Function to get the guest by name
guest* get_guest_by_name(char* name) {
  for (int i = 0; i < num_guests; i++) {
    if (strcmp(guests[i].name, name) == 0) {
      return &guests[i];
    }
  }

  return NULL;
}

// Function to get the room by number
room* get_room_by_number(int room_number) {
  for (int i = 0; i < num_rooms; i++) {
    if (rooms[i].room_number == room_number) {
      return &rooms[i];
    }
  }

  return NULL;
}

// Function to check in a guest
void check_in_guest(char* name, int room_number) {
  // Get the guest and room objects
  guest* guest = get_guest_by_name(name);
  room* room = get_room_by_number(room_number);

  // Check if the guest and room exist
  if (guest == NULL) {
    printf("Guest not found!\n");
    return;
  }

  if (room == NULL) {
    printf("Room not found!\n");
    return;
  }

  // Check if the room is available
  if (room->capacity == 0) {
    printf("Room is not available!\n");
    return;
  }

  // Check in the guest
  guest->room_number = room_number;
  guest->check_in_date = time(NULL);
  guest->num_days = 1;
  guest->total_cost = room->price;

  // Reduce the room capacity
  room->capacity--;
}

// Function to check out a guest
void check_out_guest(char* name) {
  // Get the guest object
  guest* guest = get_guest_by_name(name);

  // Check if the guest exists
  if (guest == NULL) {
    printf("Guest not found!\n");
    return;
  }

  // Check out the guest
  guest->check_out_date = time(NULL);
  guest->total_cost = guest->total_cost * guest->num_days;

  // Increase the room capacity
  room* room = get_room_by_number(guest->room_number);
  room->capacity++;
}

// Function to print the guest bill
void print_guest_bill(char* name) {
  // Get the guest object
  guest* guest = get_guest_by_name(name);

  // Check if the guest exists
  if (guest == NULL) {
    printf("Guest not found!\n");
    return;
  }

  // Print the bill
  printf("Guest Bill:\n");
  printf("Name: %s\n", guest->name);
  printf("Room Number: %d\n", guest->room_number);
  printf("Check-in Date: %s\n", ctime(&guest->check_in_date));
  printf("Check-out Date: %s\n", ctime(&guest->check_out_date));
  printf("Number of Days: %d\n", guest->num_days);
  printf("Total Cost: %f\n", guest->total_cost);
}

// Main function
int main() {
  // Add some sample guests and rooms
  add_guest((guest) {"John Doe", "123 Main Street", "555-1212", "john.doe@email.com", 101, time(NULL), 0, 0, 0.0});
  add_guest((guest) {"Jane Doe", "456 Elm Street", "555-1213", "jane.doe@email.com", 102, time(NULL), 0, 0, 0.0});
  add_room((room) {101, "Standard", 2, 100.0});
  add_room((room) {102, "Deluxe", 4, 150.0});

  // Print the guest list
  print_guest_list();

  // Print the room list
  print_room_list();

  // Check in a guest
  check_in_guest("John Doe", 101);

  // Check out a guest
  check_out_guest("John Doe");

  // Print the guest bill
  print_guest_bill("John Doe");

  return 0;
}