//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of guests that the hotel can accommodate
#define MAX_GUESTS 100

// Define the structure of a guest
typedef struct guest {
  char name[50];
  char address[100];
  char phone[20];
  char email[50];
  int room_number;
  int number_of_nights;
  float total_bill;
} guest;

// Define the structure of the hotel
typedef struct hotel {
  guest guests[MAX_GUESTS];
  int number_of_guests;
} hotel;

// Create a new guest
guest* create_guest(char* name, char* address, char* phone, char* email, int room_number, int number_of_nights, float total_bill) {
  guest* new_guest = malloc(sizeof(guest));
  strcpy(new_guest->name, name);
  strcpy(new_guest->address, address);
  strcpy(new_guest->phone, phone);
  strcpy(new_guest->email, email);
  new_guest->room_number = room_number;
  new_guest->number_of_nights = number_of_nights;
  new_guest->total_bill = total_bill;
  return new_guest;
}

// Add a guest to the hotel
void add_guest(hotel* hotel, guest* guest) {
  hotel->guests[hotel->number_of_guests] = *guest;
  hotel->number_of_guests++;
}

// Remove a guest from the hotel
void remove_guest(hotel* hotel, int index) {
  for (int i = index; i < hotel->number_of_guests - 1; i++) {
    hotel->guests[i] = hotel->guests[i + 1];
  }
  hotel->number_of_guests--;
}

// Find a guest by name
guest* find_guest_by_name(hotel* hotel, char* name) {
  for (int i = 0; i < hotel->number_of_guests; i++) {
    if (strcmp(hotel->guests[i].name, name) == 0) {
      return &hotel->guests[i];
    }
  }
  return NULL;
}

// Find a guest by room number
guest* find_guest_by_room_number(hotel* hotel, int room_number) {
  for (int i = 0; i < hotel->number_of_guests; i++) {
    if (hotel->guests[i].room_number == room_number) {
      return &hotel->guests[i];
    }
  }
  return NULL;
}

// Print the details of all guests
void print_all_guests(hotel* hotel) {
  for (int i = 0; i < hotel->number_of_guests; i++) {
    printf("Guest %d:\n", i + 1);
    printf("Name: %s\n", hotel->guests[i].name);
    printf("Address: %s\n", hotel->guests[i].address);
    printf("Phone: %s\n", hotel->guests[i].phone);
    printf("Email: %s\n", hotel->guests[i].email);
    printf("Room number: %d\n", hotel->guests[i].room_number);
    printf("Number of nights: %d\n", hotel->guests[i].number_of_nights);
    printf("Total bill: %f\n\n", hotel->guests[i].total_bill);
  }
}

// Main function
int main() {
  // Create a new hotel
  hotel* hotel = malloc(sizeof(hotel));
  hotel->number_of_guests = 0;

  // Add some guests to the hotel
  add_guest(hotel, create_guest("John Smith", "123 Main Street", "555-1212", "john.smith@email.com", 101, 3, 300.00));
  add_guest(hotel, create_guest("Jane Doe", "456 Elm Street", "555-1213", "jane.doe@email.com", 102, 2, 200.00));
  add_guest(hotel, create_guest("Bill Jones", "789 Oak Street", "555-1214", "bill.jones@email.com", 103, 1, 100.00));

  // Print the details of all guests
  print_all_guests(hotel);

  // Find a guest by name
  guest* guest = find_guest_by_name(hotel, "John Smith");
  if (guest != NULL) {
    printf("Found guest: %s\n", guest->name);
  } else {
    printf("Guest not found.\n");
  }

  // Find a guest by room number
  guest = find_guest_by_room_number(hotel, 102);
  if (guest != NULL) {
    printf("Found guest: %s\n", guest->name);
  } else {
    printf("Guest not found.\n");
  }

  // Remove a guest from the hotel
  remove_guest(hotel, 1);

  // Print the details of all guests
  print_all_guests(hotel);

  return 0;
}