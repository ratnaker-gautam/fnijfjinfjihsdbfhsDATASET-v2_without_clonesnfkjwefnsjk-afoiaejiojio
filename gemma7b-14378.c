//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
  char name[20];
  int room_number;
  int num_days;
  float total_cost;
} Guest;

Guest guests[MAX_GUESTS];

void calculate_total_cost(Guest *guest) {
  int num_days = guest->num_days;
  float room_charge = 1000;
  float service_charge = 200;
  guest->total_cost = room_charge * num_days + service_charge * num_days;
}

void check_in(Guest *guest) {
  printf("Welcome, %s! Please take your room key and enjoy your stay at the Hotel Acme.\n", guest->name);
  printf("Your room number is: %d.\n", guest->room_number);
  printf("Please let us know if you have any questions.\n");
}

void check_out(Guest *guest) {
  printf("Thank you for your stay, %s. We hope you enjoyed your time at the Hotel Acme.\n", guest->name);
  printf("Your total cost is: $%.2f.\n", guest->total_cost);
  printf("Please come again soon.\n");
}

int main() {
  int i = 0;
  for (i = 0; i < MAX_GUESTS; i++) {
    guests[i].name[0] = '\0';
    guests[i].room_number = 0;
    guests[i].num_days = 0;
    guests[i].total_cost = 0.0f;
  }

  Guest guest1;
  strcpy(guest1.name, "John Doe");
  guest1.room_number = 101;
  guest1.num_days = 3;

  calculate_total_cost(&guest1);
  check_in(&guest1);
  check_out(&guest1);

  return 0;
}