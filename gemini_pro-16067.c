//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the hotel structure
typedef struct hotel {
    char name[50];
    int num_rooms;
    int num_occupied;
    float avg_price;
} hotel_t;

// Define the guest structure
typedef struct guest {
    char name[50];
    int room_number;
    int nights_staying;
} guest_t;

// Define the reservation structure
typedef struct reservation {
    guest_t guest;
    hotel_t hotel;
    int check_in_date;
    int check_out_date;
} reservation_t;

// Function to create a new hotel
hotel_t create_hotel(char *name, int num_rooms, float avg_price) {
    hotel_t hotel;
    strcpy(hotel.name, name);
    hotel.num_rooms = num_rooms;
    hotel.num_occupied = 0;
    hotel.avg_price = avg_price;
    return hotel;
}

// Function to create a new guest
guest_t create_guest(char *name, int room_number, int nights_staying) {
    guest_t guest;
    strcpy(guest.name, name);
    guest.room_number = room_number;
    guest.nights_staying = nights_staying;
    return guest;
}

// Function to create a new reservation
reservation_t create_reservation(guest_t guest, hotel_t hotel, int check_in_date, int check_out_date) {
    reservation_t reservation;
    reservation.guest = guest;
    reservation.hotel = hotel;
    reservation.check_in_date = check_in_date;
    reservation.check_out_date = check_out_date;
    return reservation;
}

// Function to print the hotel details
void print_hotel(hotel_t hotel) {
    printf("Hotel Name: %s\n", hotel.name);
    printf("Number of Rooms: %d\n", hotel.num_rooms);
    printf("Number of Occupied Rooms: %d\n", hotel.num_occupied);
    printf("Average Price: %f\n", hotel.avg_price);
}

// Function to print the guest details
void print_guest(guest_t guest) {
    printf("Guest Name: %s\n", guest.name);
    printf("Room Number: %d\n", guest.room_number);
    printf("Nights Staying: %d\n", guest.nights_staying);
}

// Function to print the reservation details
void print_reservation(reservation_t reservation) {
    printf("Guest Name: %s\n", reservation.guest.name);
    printf("Hotel Name: %s\n", reservation.hotel.name);
    printf("Check-In Date: %d\n", reservation.check_in_date);
    printf("Check-Out Date: %d\n", reservation.check_out_date);
}

// Main function
int main() {
    // Create a new hotel
    hotel_t hotel = create_hotel("The Grand Hotel", 100, 150.0f);

    // Create a new guest
    guest_t guest = create_guest("John Doe", 101, 3);

    // Create a new reservation
    reservation_t reservation = create_reservation(guest, hotel, 20230301, 20230304);

    // Print the hotel details
    printf("Hotel Details:\n");
    print_hotel(hotel);

    // Print the guest details
    printf("\nGuest Details:\n");
    print_guest(guest);

    // Print the reservation details
    printf("\nReservation Details:\n");
    print_reservation(reservation);

    return 0;
}