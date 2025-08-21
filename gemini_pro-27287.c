//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the hotel structure
typedef struct hotel {
  char name[50];
  int num_rooms;
  double price;
  int num_available;
} hotel;

// Define the booking structure
typedef struct booking {
  char name[50];
  int num_guests;
  int num_nights;
  double total_price;
} booking;

// Create an array of hotels
hotel hotels[] = {
  {"The Ritz", 100, 200.00, 50},
  {"The Four Seasons", 150, 300.00, 75},
  {"The Peninsula", 200, 400.00, 100}
};

// Create an array of bookings
booking bookings[] = {
  {"John Smith", 2, 3, 600.00},
  {"Jane Doe", 4, 5, 1200.00},
  {"Bill Jones", 6, 7, 1800.00}
};

// Print the hotel information
void print_hotel(hotel *h) {
  printf("%s (%d rooms, $%.2f/night, %d available)\n", h->name, h->num_rooms, h->price, h->num_available);
}

// Print the booking information
void print_booking(booking *b) {
  printf("%s (%d guests, %d nights, $%.2f)\n", b->name, b->num_guests, b->num_nights, b->total_price);
}

// Main function
int main() {
  // Seed the random number generator
  srand(time(NULL));

  // Print the hotel information
  for (int i = 0; i < sizeof(hotels) / sizeof(hotel); i++) {
    print_hotel(&hotels[i]);
  }

  // Print the booking information
  for (int i = 0; i < sizeof(bookings) / sizeof(booking); i++) {
    print_booking(&bookings[i]);
  }

  // Get a random hotel
  int hotel_index = rand() % (sizeof(hotels) / sizeof(hotel));
  hotel *h = &hotels[hotel_index];

  // Get a random booking
  int booking_index = rand() % (sizeof(bookings) / sizeof(booking));
  booking *b = &bookings[booking_index];

  // Check if the hotel has enough available rooms
  if (h->num_available >= b->num_guests) {
    // Book the hotel
    h->num_available -= b->num_guests;
    b->total_price = b->num_nights * h->price;

    // Print the confirmation message
    printf("Booking confirmed for %s at %s for %d nights for a total of $%.2f.\n", b->name, h->name, b->num_nights, b->total_price);
  } else {
    // Print the error message
    printf("Sorry, there are not enough rooms available at %s.\n", h->name);
  }

  return 0;
}