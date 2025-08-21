//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>

#define MAX_GUESTS 10

typedef struct Guest {
  char name[50];
  int room_no;
  int num_days;
  float total_cost;
} Guest;

Guest guests[MAX_GUESTS];

void calculate_cost(Guest *guest) {
  int days = guest->num_days;
  float room_charge = 1000;
  guest->total_cost = days * room_charge;
}

void check_in(Guest *guest) {
  printf("Welcome, %s, to the Hotel Grand! Please take your room key and enjoy your stay.\n", guest->name);
  printf("Your room number is %d.\n", guest->room_no);
}

void check_out(Guest *guest) {
  printf("Thank you for staying at the Hotel Grand, %s. We hope you enjoyed your stay.\n", guest->name);
  printf("Your total cost is $%.2f.\n", guest->total_cost);
}

int main() {
  int i = 0;
  for (i = 0; i < MAX_GUESTS; i++) {
    guests[i].name[0] = '\0';
    guests[i].room_no = 0;
    guests[i].num_days = 0;
    guests[i].total_cost = 0.0f;
  }

  Guest *guest = &guests[0];
  guest->name[0] = 'J';
  guest->name[1] = 'a';
  guest->room_no = 101;
  guest->num_days = 3;

  calculate_cost(guest);
  check_in(guest);
  check_out(guest);

  return 0;
}