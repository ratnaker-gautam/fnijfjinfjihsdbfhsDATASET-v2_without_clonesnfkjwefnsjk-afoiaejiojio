//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: brave
#include <stdio.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
  char name[50];
  int room_number;
  char status;
} Guest;

Guest guests[MAX_GUESTS];

void check_in(Guest *guest) {
  guest->status = 'O';
  printf("Welcome, %s! You have been assigned room number %d.\n", guest->name, guest->room_number);
}

void check_out(Guest *guest) {
  guest->status = 'X';
  printf("Goodbye, %s. We hope you enjoyed your stay.\n", guest->name);
}

int main() {
  int i;
  for (i = 0; i < MAX_GUESTS; i++) {
    guests[i].name[0] = '\0';
    guests[i].room_number = -1;
  }

  Guest guest;
  guest.name[0] = 'J';
  guest.room_number = 101;
  check_in(&guest);

  guest.name[0] = 'A';
  guest.room_number = 102;
  check_in(&guest);

  guest.name[0] = 'S';
  guest.room_number = 103;
  check_in(&guest);

  guest.name[0] = 'E';
  check_out(&guest);

  for (i = 0; i < MAX_GUESTS; i++) {
    if (guests[i].status == 'O') {
      printf("Guest name: %s, Room number: %d\n", guests[i].name, guests[i].room_number);
    }
  }

  return 0;
}