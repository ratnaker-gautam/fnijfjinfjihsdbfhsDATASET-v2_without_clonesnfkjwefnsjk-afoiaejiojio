//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 10

typedef struct Guest {
  char name[50];
  int room_no;
  int days;
  struct Guest *next;
} Guest;

Guest *insertGuest(Guest *head) {
  Guest *newGuest = (Guest *)malloc(sizeof(Guest));

  printf("Enter your name: ");
  scanf("%s", newGuest->name);

  printf("Enter your room number: ");
  scanf("%d", &newGuest->room_no);

  printf("Enter the number of days you will be staying: ");
  scanf("%d", &newGuest->days);

  newGuest->next = head;
  head = newGuest;

  return head;
}

void printGuests(Guest *head) {
  Guest *currentGuest = head;

  printf("Guests:\n");
  while (currentGuest) {
    printf("%s, room number %d, days %d\n", currentGuest->name, currentGuest->room_no, currentGuest->days);
    currentGuest = currentGuest->next;
  }
}

void calculateBill(Guest *head) {
  Guest *currentGuest = head;
  int total_bill = 0;

  printf("Total bill:\n");
  while (currentGuest) {
    int days = currentGuest->days;
    int room_no = currentGuest->room_no;

    // Calculate the cost of the room per day
    int cost_per_day = 1000 + room_no * 200;

    // Calculate the total cost of the stay
    int total_cost = days * cost_per_day;

    printf("%s, total cost %d\n", currentGuest->name, total_cost);
    total_bill += total_cost;
    currentGuest = currentGuest->next;
  }

  printf("Total bill: %d\n", total_bill);
}

int main() {
  Guest *head = NULL;

  while (1) {
    printf("Enter 1 to insert a guest, 2 to print guests, 3 to calculate bill: ");
    int choice = scanf("%d");

    switch (choice) {
      case 1:
        head = insertGuest(head);
        break;
      case 2:
        printGuests(head);
        break;
      case 3:
        calculateBill(head);
        break;
      default:
        printf("Invalid choice.\n");
    }

    if (head) {
      printGuests(head);
    }

    printf("Press any key to continue...");
    getchar();
  }

  return 0;
}