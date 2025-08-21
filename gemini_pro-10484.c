//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char name[32];
  int age;
  char gender;
} guest;

typedef struct {
  int room_number;
  int num_guests;
  guest guests[4];
} room;

typedef struct {
  int num_rooms;
  room rooms[100];
} hotel;

hotel post_apocalyptic_hotel() {
  hotel h;
  h.num_rooms = 10;
  for (int i = 0; i < h.num_rooms; i++) {
    h.rooms[i].room_number = i + 1;
    h.rooms[i].num_guests = rand() % 4;
    for (int j = 0; j < h.rooms[i].num_guests; j++) {
      strcpy(h.rooms[i].guests[j].name, "Guest");
      h.rooms[i].guests[j].age = rand() % 100;
      h.rooms[i].guests[j].gender = rand() % 2 ? 'M' : 'F';
    }
  }
  return h;
}

void print_hotel(hotel h) {
  printf("Post-Apocalyptic Hotel\n");
  for (int i = 0; i < h.num_rooms; i++) {
    printf("Room %d: %d guests\n", h.rooms[i].room_number, h.rooms[i].num_guests);
    for (int j = 0; j < h.rooms[i].num_guests; j++) {
      printf("  %s, %d, %c\n", h.rooms[i].guests[j].name, h.rooms[i].guests[j].age, h.rooms[i].guests[j].gender);
    }
  }
}

int main() {
  hotel h = post_apocalyptic_hotel();
  print_hotel(h);
  return 0;
}