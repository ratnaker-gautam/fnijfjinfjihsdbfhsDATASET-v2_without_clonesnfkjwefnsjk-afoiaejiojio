//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures

typedef struct {
    int id;
    char name[50];
    int guests;
    int room_number;
    char check_in_date[11];
    char check_out_date[11];
} Booking;

typedef struct {
    int id;
    char name[50];
    int type;
    int price;
} Room;

// Functions

void print_booking(Booking booking) {
    printf("Booking ID: %d\n", booking.id);
    printf("Guest name: %s\n", booking.name);
    printf("Guests: %d\n", booking.guests);
    printf("Room number: %d\n", booking.room_number);
    printf("Check-in date: %s\n", booking.check_in_date);
    printf("Check-out date: %s\n", booking.check_out_date);
}

void print_room(Room room) {
    printf("Room ID: %d\n", room.id);
    printf("Room name: %s\n", room.name);
    printf("Room type: %d\n", room.type);
    printf("Room price: %d\n", room.price);
}

void print_rooms(Room rooms[], int size) {
    for (int i = 0; i < size; i++) {
        print_room(rooms[i]);
    }
}

void print_bookings(Booking bookings[], int size) {
    for (int i = 0; i < size; i++) {
        print_booking(bookings[i]);
    }
}

int main() {
    // Initialize bookings
    Booking bookings[5] = {
        {1, "John Doe", 2, 101, "2023-02-01", "2023-02-03"},
        {2, "Jane Doe", 1, 102, "2023-02-02", "2023-02-04"},
        {3, "Bob Smith", 3, 103, "2023-02-03", "2023-02-05"},
        {4, "Alice Brown", 2, 104, "2023-02-04", "2023-02-06"},
        {5, "Mike Johnson", 1, 105, "2023-02-05", "2023-02-07"}
    };

    // Initialize rooms
    Room rooms[5] = {
        {101, "Standard Room", 1, 100},
        {102, "Deluxe Room", 2, 200},
        {103, "Suite", 3, 300},
        {104, "Family Suite", 4, 400},
        {105, "Presidential Suite", 5, 500}
    };

    // Print bookings
    print_bookings(bookings, 5);

    // Print rooms
    print_rooms(rooms, 5);

    return 0;
}