//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20

typedef struct Guest {
  char name[50];
  int room_no;
  float balance;
} Guest;

typedef struct Room {
  int room_no;
  char type;
  int capacity;
  float rate;
} Room;

Guest guests[MAX_GUESTS];
Room rooms[MAX_ROOMS];

void initialize() {
  for (int i = 0; i < MAX_GUESTS; i++) {
    guests[i].balance = 0;
  }

  for (int i = 0; i < MAX_ROOMS; i++) {
    rooms[i].rate = 0;
  }
}

void check_in(char name, int room_no) {
  for (int i = 0; i < MAX_GUESTS; i++) {
    if (strcmp(guests[i].name, name) == 0) {
      guests[i].room_no = room_no;
      return;
    }
  }

  // Guest not found, create new guest
  Guest new_guest;
  strcpy(new_guest.name, name);
  new_guest.room_no = room_no;
  new_guest.balance = 0;

  guests[MAX_GUESTS - 1] = new_guest;
}

void check_out(char name) {
  for (int i = 0; i < MAX_GUESTS; i++) {
    if (strcmp(guests[i].name, name) == 0) {
      guests[i].room_no = -1;
      return;
    }
  }

  // Guest not found
  printf("Error: Guest not found.\n");
}

void calculate_bill(char name) {
  float total_bill = 0;

  for (int i = 0; i < MAX_ROOMS; i++) {
    if (rooms[i].type == 'A' && guests[i].room_no == rooms[i].room_no) {
      total_bill += rooms[i].rate;
    }
  }

  for (int i = 0; i < MAX_GUESTS; i++) {
    if (strcmp(guests[i].name, name) == 0) {
      guests[i].balance += total_bill;
      return;
    }
  }

  // Guest not found
  printf("Error: Guest not found.\n");
}

int main() {
  initialize();

  check_in("John Doe", 101);
  check_in("Jane Doe", 102);

  rooms[0].type = 'A';
  rooms[0].rate = 1000;

  calculate_bill("John Doe");

  printf("John Doe's balance: %f\n", guests[0].balance);

  check_out("Jane Doe");

  calculate_bill("John Doe");

  printf("John Doe's balance: %f\n", guests[0].balance);

  return 0;
}