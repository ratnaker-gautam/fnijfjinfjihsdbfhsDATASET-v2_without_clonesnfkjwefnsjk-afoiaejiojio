//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of rooms and guests
#define MAX_ROOMS 100
#define MAX_GUESTS 500

// Define the room types
typedef enum {
  STANDARD,
  DELUXE,
  SUITE
} room_type;

// Define the guest data structure
typedef struct {
  char name[50];
  char address[100];
  char phone[20];
  char email[50];
  room_type room_type;
  int num_nights;
  float total_cost;
} guest;

// Define the hotel data structure
typedef struct {
  guest guests[MAX_GUESTS];
  int num_guests;
  int num_rooms[3];
  float total_revenue;
} hotel;

// Initialize the hotel data structure
hotel hotel_data = {
  .num_guests = 0,
  .num_rooms = {0, 0, 0},
  .total_revenue = 0.0
};

// Function to add a new guest to the hotel
void add_guest(guest *guest_data) {
  // Check if the number of guests has reached the maximum
  if (hotel_data.num_guests >= MAX_GUESTS) {
    printf("Error: The hotel is full.\n");
    return;
  }

  // Add the guest to the hotel data structure
  hotel_data.guests[hotel_data.num_guests] = *guest_data;
  hotel_data.num_guests++;

  // Increment the number of rooms of the specified type
  hotel_data.num_rooms[guest_data->room_type]++;

  // Calculate the total cost of the stay
  guest_data->total_cost = guest_data->num_nights * 100.0;

  // Add the total cost to the total revenue
  hotel_data.total_revenue += guest_data->total_cost;
}

// Function to print the details of all guests
void print_guests() {
  // Iterate over the guests and print their details
  for (int i = 0; i < hotel_data.num_guests; i++) {
    printf("Guest %d:\n", i + 1);
    printf("Name: %s\n", hotel_data.guests[i].name);
    printf("Address: %s\n", hotel_data.guests[i].address);
    printf("Phone: %s\n", hotel_data.guests[i].phone);
    printf("Email: %s\n", hotel_data.guests[i].email);
    printf("Room Type: %d\n", hotel_data.guests[i].room_type);
    printf("Number of Nights: %d\n", hotel_data.guests[i].num_nights);
    printf("Total Cost: %.2f\n\n", hotel_data.guests[i].total_cost);
  }
}

// Function to print the hotel summary
void print_summary() {
  // Print the number of guests
  printf("Number of Guests: %d\n", hotel_data.num_guests);

  // Print the number of rooms of each type
  printf("Number of Standard Rooms: %d\n", hotel_data.num_rooms[STANDARD]);
  printf("Number of Deluxe Rooms: %d\n", hotel_data.num_rooms[DELUXE]);
  printf("Number of Suites: %d\n", hotel_data.num_rooms[SUITE]);

  // Print the total revenue
  printf("Total Revenue: %.2f\n", hotel_data.total_revenue);
}

// Main function
int main() {
  // Create a new guest
  guest guest1 = {
    .name = "John Doe",
    .address = "123 Main Street",
    .phone = "555-123-4567",
    .email = "john.doe@example.com",
    .room_type = STANDARD,
    .num_nights = 3
  };

  // Add the guest to the hotel
  add_guest(&guest1);

  // Print the details of all guests
  print_guests();

  // Print the hotel summary
  print_summary();

  return 0;
}