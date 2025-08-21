//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Hotel structure
typedef struct Hotel {
  char name[50];
  char address[50];
  int num_rooms;
  int num_occupied;
  float price;
} Hotel;

void print_triangle() {
  printf("  ^  \n");
  printf(" / \\ \n");
  printf("/   \\\n");
  printf("-----");
}

void print_rectangle() {
  printf("  +---+  \n");
  printf("  |   |  \n");
  printf("  |   |  \n");
  printf("  +---+  ");
}

void print_diamond() {
  printf("   ^   \n");
  printf("  / \\  \n");
  printf(" /   \\ \n");
  printf("/     \\\n");
  printf(" \\   / \n");
  printf("  \\ /  \n");
  printf("   v   \n");
}

void print_hotel(Hotel hotel) {
  printf("Hotel: %s\n", hotel.name);
  printf("Address: %s\n", hotel.address);
  printf("Number of rooms: %d\n", hotel.num_rooms);
  printf("Number of occupied rooms: %d\n", hotel.num_occupied);
  printf("Price: %.2f\n", hotel.price);
}

int main() {
  // Create a hotel
  Hotel hotel = {
    "The Ritz-Carlton",
    "111 Park Avenue, New York, NY 10017",
    500,
    300,
    450.00
  };

  // Print the hotel details
  print_triangle();
  print_hotel(hotel);
  print_rectangle();

  // Check if the hotel is full
  if (hotel.num_occupied == hotel.num_rooms) {
    printf("The hotel is full.\n");
  } else {
    printf("The hotel is not full.\n");
  }

  // Check if the hotel is expensive
  if (hotel.price > 300.00) {
    printf("The hotel is expensive.\n");
  } else {
    printf("The hotel is not expensive.\n");
  }

  // Print the hotel details again
  print_diamond();
  print_hotel(hotel);
  print_rectangle();

  return 0;
}