//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a room in the hotel
struct room {
  int id;
  int floor;
  int price;
  int status; // 0 = vacant, 1 = occupied
};

// Structure to represent a hotel
struct hotel {
  int id;
  char name[100];
  int rooms_count;
  struct room rooms[100];
};

// Function to create a new hotel
void create_hotel(struct hotel *h, int id, char *name, int rooms_count) {
  h->id = id;
  strcpy(h->name, name);
  h->rooms_count = rooms_count;
}

// Function to add a room to the hotel
void add_room(struct hotel *h, int id, int floor, int price, int status) {
  struct room r = {id, floor, price, status};
  h->rooms[h->rooms_count] = r;
  h->rooms_count++;
}

// Function to search for a room in the hotel
struct room *search_room(struct hotel *h, int id) {
  for (int i = 0; i < h->rooms_count; i++) {
    if (h->rooms[i].id == id) {
      return &h->rooms[i];
    }
  }
  return NULL;
}

// Function to update the status of a room
void update_room_status(struct hotel *h, int id, int status) {
  struct room *r = search_room(h, id);
  if (r != NULL) {
    r->status = status;
  }
}

// Function to print the hotel information
void print_hotel(struct hotel *h) {
  printf("Hotel ID: %d\n", h->id);
  printf("Hotel Name: %s\n", h->name);
  printf("Rooms Count: %d\n", h->rooms_count);
  for (int i = 0; i < h->rooms_count; i++) {
    printf("Room %d: ID = %d, Floor = %d, Price = %d, Status = %d\n", i, h->rooms[i].id, h->rooms[i].floor, h->rooms[i].price, h->rooms[i].status);
  }
}

int main() {
  struct hotel h = {1, "Hotel XYZ", 5};
  create_hotel(&h, 1, "Hotel XYZ", 5);
  add_room(&h, 1, 1, 1000, 0);
  add_room(&h, 2, 2, 2000, 0);
  add_room(&h, 3, 3, 3000, 0);
  add_room(&h, 4, 4, 4000, 0);
  add_room(&h, 5, 5, 5000, 0);
  print_hotel(&h);
  update_room_status(&h, 3, 1);
  print_hotel(&h);
  return 0;
}