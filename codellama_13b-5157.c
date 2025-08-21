//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CUSTOMERS 100
#define MAX_ROOMS 100
#define MAX_BOOKINGS 100

typedef struct {
  int id;
  char name[50];
  char email[50];
  char phone[50];
} Customer;

typedef struct {
  int id;
  char name[50];
  int price;
  int capacity;
} Room;

typedef struct {
  int id;
  Customer customer;
  Room room;
  time_t checkin_date;
  time_t checkout_date;
} Booking;

void print_customers(Customer *customers, int num_customers) {
  printf("Customers:\n");
  for (int i = 0; i < num_customers; i++) {
    printf("%d. %s (%s, %s)\n", customers[i].id, customers[i].name, customers[i].email, customers[i].phone);
  }
}

void print_rooms(Room *rooms, int num_rooms) {
  printf("Rooms:\n");
  for (int i = 0; i < num_rooms; i++) {
    printf("%d. %s (%d, %d)\n", rooms[i].id, rooms[i].name, rooms[i].price, rooms[i].capacity);
  }
}

void print_bookings(Booking *bookings, int num_bookings) {
  printf("Bookings:\n");
  for (int i = 0; i < num_bookings; i++) {
    printf("%d. %s (%s, %s) - %s (%d, %d)\n", bookings[i].customer.id, bookings[i].customer.name, bookings[i].customer.email, bookings[i].customer.phone, bookings[i].room.name, bookings[i].room.price, bookings[i].room.capacity);
  }
}

int main() {
  Customer customers[MAX_CUSTOMERS];
  Room rooms[MAX_ROOMS];
  Booking bookings[MAX_BOOKINGS];
  int num_customers = 0;
  int num_rooms = 0;
  int num_bookings = 0;

  // Initialize customers
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    customers[i].id = i + 1;
    customers[i].name[0] = '\0';
    customers[i].email[0] = '\0';
    customers[i].phone[0] = '\0';
  }

  // Initialize rooms
  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].id = i + 1;
    rooms[i].name[0] = '\0';
    rooms[i].price = 0;
    rooms[i].capacity = 0;
  }

  // Initialize bookings
  for (int i = 0; i < MAX_BOOKINGS; i++) {
    bookings[i].customer.id = 0;
    bookings[i].room.id = 0;
    bookings[i].checkin_date = 0;
    bookings[i].checkout_date = 0;
  }

  // Print customers
  print_customers(customers, num_customers);

  // Print rooms
  print_rooms(rooms, num_rooms);

  // Print bookings
  print_bookings(bookings, num_bookings);

  return 0;
}