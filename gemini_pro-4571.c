//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct room {
  int number;
  char type;
  float price;
  int availability;
};

struct hotel {
  char name[50];
  char address[100];
  char phone[20];
  struct room rooms[100];
  int num_rooms;
};

void print_hotel(struct hotel *hotel) {
  printf("Hotel: %s\n", hotel->name);
  printf("Address: %s\n", hotel->address);
  printf("Phone: %s\n", hotel->phone);
  printf("Number of rooms: %d\n", hotel->num_rooms);
  for (int i = 0; i < hotel->num_rooms; i++) {
    printf("Room %d: %c, $%.2f, availability: %d\n", hotel->rooms[i].number, hotel->rooms[i].type, hotel->rooms[i].price, hotel->rooms[i].availability);
  }
}

void book_room(struct hotel *hotel, int room_number) {
  if (hotel->rooms[room_number - 1].availability == 1) {
    hotel->rooms[room_number - 1].availability = 0;
    printf("Room %d booked successfully.\n", room_number);
  } else {
    printf("Room %d is not available.\n", room_number);
  }
}

void cancel_booking(struct hotel *hotel, int room_number) {
  if (hotel->rooms[room_number - 1].availability == 0) {
    hotel->rooms[room_number - 1].availability = 1;
    printf("Booking for room %d cancelled successfully.\n", room_number);
  } else {
    printf("Room %d is not booked.\n", room_number);
  }
}

int main() {
  struct hotel hotel = {
    .name = "The Turing Hotel",
    .address = "123 Main Street, Turingville",
    .phone = "555-123-4567",
    .num_rooms = 100,
    .rooms = {
      { .number = 1, .type = 'S', .price = 100.00, .availability = 1 },
      { .number = 2, .type = 'S', .price = 100.00, .availability = 1 },
      { .number = 3, .type = 'S', .price = 100.00, .availability = 1 },
      { .number = 4, .type = 'D', .price = 150.00, .availability = 1 },
      { .number = 5, .type = 'D', .price = 150.00, .availability = 1 },
      { .number = 6, .type = 'D', .price = 150.00, .availability = 1 },
      { .number = 7, .type = 'Q', .price = 200.00, .availability = 1 },
      { .number = 8, .type = 'Q', .price = 200.00, .availability = 1 },
      { .number = 9, .type = 'Q', .price = 200.00, .availability = 1 },
      { .number = 10, .type = 'K', .price = 250.00, .availability = 1 },
    }
  };

  print_hotel(&hotel);

  book_room(&hotel, 1);
  book_room(&hotel, 5);
  book_room(&hotel, 10);

  print_hotel(&hotel);

  cancel_booking(&hotel, 1);
  cancel_booking(&hotel, 5);
  cancel_booking(&hotel, 10);

  print_hotel(&hotel);

  return 0;
}