//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store guest information
typedef struct Guest {
  char name[50];
  char address[100];
  char phone[20];
  char email[50];
  int room_number;
  int days_stayed;
  float bill_amount;
} Guest;

// Function to add a new guest
void add_guest(Guest *guests, int *num_guests) {
  // Get guest information from user
  printf("Enter guest name: ");
  scanf("%s", guests[*num_guests].name);

  printf("Enter guest address: ");
  scanf(" %[^\n]%*c", guests[*num_guests].address);

  printf("Enter guest phone number: ");
  scanf("%s", guests[*num_guests].phone);

  printf("Enter guest email: ");
  scanf("%s", guests[*num_guests].email);

  printf("Enter room number: ");
  scanf("%d", &guests[*num_guests].room_number);

  printf("Enter number of days stayed: ");
  scanf("%d", &guests[*num_guests].days_stayed);

  // Calculate bill amount
  guests[*num_guests].bill_amount = guests[*num_guests].days_stayed * 100.0;

  // Increment number of guests
  (*num_guests)++;
}

// Function to display guest information
void display_guest(Guest guest) {
  printf("Guest name: %s\n", guest.name);
  printf("Guest address: %s\n", guest.address);
  printf("Guest phone number: %s\n", guest.phone);
  printf("Guest email: %s\n", guest.email);
  printf("Room number: %d\n", guest.room_number);
  printf("Days stayed: %d\n", guest.days_stayed);
  printf("Bill amount: %.2f\n", guest.bill_amount);
}

// Function to search for a guest by name
int search_guest(Guest *guests, int num_guests, char *name) {
  for (int i = 0; i < num_guests; i++) {
    if (strcmp(guests[i].name, name) == 0) {
      return i;
    }
  }
  return -1;
}

// Function to update guest information
void update_guest(Guest *guests, int index) {
  // Get updated guest information from user
  printf("Enter updated guest name: ");
  scanf("%s", guests[index].name);

  printf("Enter updated guest address: ");
  scanf(" %[^\n]%*c", guests[index].address);

  printf("Enter updated guest phone number: ");
  scanf("%s", guests[index].phone);

  printf("Enter updated guest email: ");
  scanf("%s", guests[index].email);

  printf("Enter updated room number: ");
  scanf("%d", &guests[index].room_number);

  printf("Enter updated number of days stayed: ");
  scanf("%d", &guests[index].days_stayed);

  // Calculate updated bill amount
  guests[index].bill_amount = guests[index].days_stayed * 100.0;
}

// Function to delete a guest
void delete_guest(Guest *guests, int *num_guests, int index) {
  // Shift guests after the deleted guest to the left
  for (int i = index; i < *num_guests - 1; i++) {
    guests[i] = guests[i + 1];
  }

  // Decrement number of guests
  (*num_guests)--;
}

// Main function
int main() {
  // Initialize array of guests
  Guest guests[100];
  int num_guests = 0;

  // Display menu
  int choice;
  do {
    printf("\n\nHOTEL MANAGEMENT SYSTEM\n");
    printf("1. Add guest\n");
    printf("2. Display guest information\n");
    printf("3. Search for guest by name\n");
    printf("4. Update guest information\n");
    printf("5. Delete guest\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    // Perform selected action
    switch (choice) {
      case 1:
        add_guest(guests, &num_guests);
        break;
      case 2:
        for (int i = 0; i < num_guests; i++) {
          display_guest(guests[i]);
        }
        break;
      case 3:
        char name[50];
        printf("Enter guest name: ");
        scanf("%s", name);
        int index = search_guest(guests, num_guests, name);
        if (index == -1) {
          printf("Guest not found!\n");
        } else {
          display_guest(guests[index]);
        }
        break;
      case 4:
        printf("Enter guest name to update: ");
        scanf("%s", name);
        index = search_guest(guests, num_guests, name);
        if (index == -1) {
          printf("Guest not found!\n");
        } else {
          update_guest(guests, index);
        }
        break;
      case 5:
        printf("Enter guest name to delete: ");
        scanf("%s", name);
        index = search_guest(guests, num_guests, name);
        if (index == -1) {
          printf("Guest not found!\n");
        } else {
          delete_guest(guests, &num_guests, index);
        }
        break;
      case 6:
        printf("Exiting...\n");
        break;
      default:
        printf("Invalid choice!\n");
    }
  } while (choice != 6);

  return 0;
}