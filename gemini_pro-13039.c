//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

struct room {
  int room_number;
  int room_type; // 0: single, 1: double, 2: suite
  int room_status; // 0: available, 1: occupied, 2: reserved
  int num_guests;
  float price;
};

struct reservation {
  int reservation_number;
  char *guest_name;
  char *guest_email;
  char *guest_phone;
  int room_number;
  int check_in_date;
  int check_out_date;
};

// initialise hotel data
struct room rooms[] = {
  { 100, 0, 0, 0, 100.0 },
  { 101, 0, 0, 0, 100.0 },
  { 102, 1, 0, 0, 150.0 },
  { 103, 1, 0, 0, 150.0 },
  { 104, 2, 0, 0, 200.0 },
  { 105, 2, 0, 0, 200.0 }
};

struct reservation reservations[] = {
  { 100, "John Smith", "john.smith@example.com", "555-1212", 102, 20230301, 20230303 },
  { 101, "Jane Doe", "jane.doe@example.com", "555-1213", 104, 20230305, 20230307 }
};

int num_rooms = sizeof(rooms) / sizeof(rooms[0]);
int num_reservations = sizeof(reservations) / sizeof(reservations[0]);

// function to print room details
void print_room(struct room room) {
  printf("Room Number: %d\n", room.room_number);
  printf("Room Type: %s\n", room.room_type == 0 ? "Single" : room.room_type == 1 ? "Double" : "Suite");
  printf("Room Status: %s\n", room.room_status == 0 ? "Available" : room.room_status == 1 ? "Occupied" : "Reserved");
  printf("Number of Guests: %d\n", room.num_guests);
  printf("Price: %.2f\n", room.price);
  printf("\n");
}

// function to print reservation details
void print_reservation(struct reservation reservation) {
  printf("Reservation Number: %d\n", reservation.reservation_number);
  printf("Guest Name: %s\n", reservation.guest_name);
  printf("Guest Email: %s\n", reservation.guest_email);
  printf("Guest Phone: %s\n", reservation.guest_phone);
  printf("Room Number: %d\n", reservation.room_number);
  printf("Check-In Date: %d\n", reservation.check_in_date);
  printf("Check-Out Date: %d\n", reservation.check_out_date);
  printf("\n");
}

int main() {
  // print hotel data
  printf("Rooms:\n");
  for (int i = 0; i < num_rooms; i++) {
    print_room(rooms[i]);
  }

  printf("\nReservations:\n");
  for (int i = 0; i < num_reservations; i++) {
    print_reservation(reservations[i]);
  }

  return 0;
}