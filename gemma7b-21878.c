//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROOMS 10

typedef struct Room {
    int number;
    char status;
    struct Guest *guest;
} Room;

typedef struct Guest {
    char name[20];
    int room_number;
    struct Booking *booking;
} Guest;

typedef struct Booking {
    char date[20];
    int number_of_rooms;
    struct Payment *payment;
} Booking;

typedef struct Payment {
    char card_number[20];
    int amount;
} Payment;

Room rooms[MAX_ROOMS];
Guest guests[MAX_ROOMS];
Booking bookings[MAX_ROOMS];
Payment payments[MAX_ROOMS];

void initialize_hotel() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].number = i + 1;
        rooms[i].status = 'O';
        rooms[i].guest = NULL;
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        guests[i].name[0] = '\0';
        guests[i].room_number = 0;
        guests[i].booking = NULL;
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        bookings[i].date[0] = '\0';
        bookings[i].number_of_rooms = 0;
        bookings[i].payment = NULL;
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        payments[i].card_number[0] = '\0';
        payments[i].amount = 0;
    }
}

int main() {
    initialize_hotel();

    return 0;
}