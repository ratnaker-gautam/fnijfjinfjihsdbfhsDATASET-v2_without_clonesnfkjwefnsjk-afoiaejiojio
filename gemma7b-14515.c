//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ROOM_NUMBER_SIZE 20
#define AVAILABLE_SIZE 10

typedef struct Room {
    int room_number;
    char available;
    struct Guest *guest;
} Room;

typedef struct Guest {
    char name[50];
    int room_number;
    struct Booking *booking;
} Guest;

typedef struct Booking {
    char date[20];
    int number_of_days;
    struct Room *room;
} Booking;

Room rooms[ROOM_NUMBER_SIZE];
Guest guests[AVAILABLE_SIZE];
Booking bookings[AVAILABLE_SIZE];

void initialize_rooms() {
    for (int i = 0; i < ROOM_NUMBER_SIZE; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].available = 'Y';
        rooms[i].guest = NULL;
    }
}

void initialize_guests() {
    for (int i = 0; i < AVAILABLE_SIZE; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_number = 0;
        guests[i].booking = NULL;
    }
}

void initialize_bookings() {
    for (int i = 0; i < AVAILABLE_SIZE; i++) {
        bookings[i].date[0] = '\0';
        bookings[i].number_of_days = 0;
        bookings[i].room = NULL;
    }
}

int main() {
    initialize_rooms();
    initialize_guests();
    initialize_bookings();

    return 0;
}