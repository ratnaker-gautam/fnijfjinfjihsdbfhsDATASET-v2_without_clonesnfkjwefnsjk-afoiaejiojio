//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Hotel {
    char name[50];
    char address[100];
    int num_rooms;
    float price_per_night;
} Hotel;

typedef struct Guest {
    char name[50];
    char address[100];
    char phone_number[20];
    int num_nights;
    float total_cost;
} Guest;

void print_hotel_info(Hotel hotel) {
    printf("Hotel: %s\n", hotel.name);
    printf("Address: %s\n", hotel.address);
    printf("Number of rooms: %d\n", hotel.num_rooms);
    printf("Price per night: %.2f\n", hotel.price_per_night);
}

void print_guest_info(Guest guest) {
    printf("Guest: %s\n", guest.name);
    printf("Address: %s\n", guest.address);
    printf("Phone number: %s\n", guest.phone_number);
    printf("Number of nights: %d\n", guest.num_nights);
    printf("Total cost: %.2f\n", guest.total_cost);
}

int main() {
    // Create a hotel.
    Hotel hotel;
    strcpy(hotel.name, "The Turing Hotel");
    strcpy(hotel.address, "123 Turing Road");
    hotel.num_rooms = 100;
    hotel.price_per_night = 100.00;

    // Create a guest.
    Guest guest;
    strcpy(guest.name, "Alan Turing");
    strcpy(guest.address, "456 Turing Lane");
    strcpy(guest.phone_number, "555-1212");
    guest.num_nights = 3;
    guest.total_cost = 300.00;

    // Print the hotel and guest information.
    print_hotel_info(hotel);
    printf("\n");
    print_guest_info(guest);

    return 0;
}