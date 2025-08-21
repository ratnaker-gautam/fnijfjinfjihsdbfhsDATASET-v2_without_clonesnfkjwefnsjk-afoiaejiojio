//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Room types
typedef enum room_type {
  STANDARD,
  DELUXE,
  SUITE
} room_type;

// Room data
typedef struct room {
  int number;
  room_type type;
  int capacity;
  int price;
  int status; // 0: available, 1: occupied, 2: reserved
} room;

// Guest data
typedef struct guest {
  char name[50];
  char email[50];
  char phone[20];
  char arrival_date[20];
  char departure_date[20];
  room_type room_type;
  int num_guests;
  int room_number;
  int status; // 0: checked in, 1: checked out
} guest;

// System data
room rooms[100];
guest guests[100];
int num_rooms = 0;
int num_guests = 0;

// Functions
void add_room(room_type type, int capacity, int price) {
  rooms[num_rooms].number = num_rooms + 1;
  rooms[num_rooms].type = type;
  rooms[num_rooms].capacity = capacity;
  rooms[num_rooms].price = price;
  rooms[num_rooms].status = 0;
  num_rooms++;
}

void add_guest(char *name, char *email, char *phone, char *arrival_date, char *departure_date, room_type room_type, int num_guests) {
  strcpy(guests[num_guests].name, name);
  strcpy(guests[num_guests].email, email);
  strcpy(guests[num_guests].phone, phone);
  strcpy(guests[num_guests].arrival_date, arrival_date);
  strcpy(guests[num_guests].departure_date, departure_date);
  guests[num_guests].room_type = room_type;
  guests[num_guests].num_guests = num_guests;
  guests[num_guests].room_number = -1;
  guests[num_guests].status = 0;
  num_guests++;
}

void check_in_guest(guest *guest) {
  // Find an available room
  int room_number = -1;
  for (int i = 0; i < num_rooms; i++) {
    if (rooms[i].type == guest->room_type && rooms[i].status == 0) {
      room_number = i;
      break;
    }
  }

  // If no room is available, display an error message
  if (room_number == -1) {
    printf("No room available for this guest.\n");
    return;
  }

  // Assign the room to the guest
  guest->room_number = room_number;
  rooms[room_number].status = 1;

  // Update the guest's status
  guest->status = 0;
}

void check_out_guest(guest *guest) {
  // Release the room
  rooms[guest->room_number].status = 0;

  // Update the guest's status
  guest->status = 1;
}

void print_guest_information(guest *guest) {
  printf("Guest name: %s\n", guest->name);
  printf("Guest email: %s\n", guest->email);
  printf("Guest phone: %s\n", guest->phone);
  printf("Guest arrival date: %s\n", guest->arrival_date);
  printf("Guest departure date: %s\n", guest->departure_date);
  printf("Guest room type: %d\n", guest->room_type);
  printf("Guest number of guests: %d\n", guest->num_guests);
  printf("Guest room number: %d\n", guest->room_number);
  printf("Guest status: %d\n", guest->status);
}

int main() {
  // Initialize the system
  add_room(STANDARD, 2, 100);
  add_room(DELUXE, 4, 200);
  add_room(SUITE, 6, 300);

  // Add some guests
  add_guest("John Doe", "john.doe@example.com", "555-123-4567", "2023-03-01", "2023-03-03", STANDARD, 2);
  add_guest("Jane Doe", "jane.doe@example.com", "555-234-5678", "2023-03-04", "2023-03-06", DELUXE, 3);

  // Check in the guests
  check_in_guest(&guests[0]);
  check_in_guest(&guests[1]);

  // Print the guest information
  print_guest_information(&guests[0]);
  print_guest_information(&guests[1]);

  return 0;
}