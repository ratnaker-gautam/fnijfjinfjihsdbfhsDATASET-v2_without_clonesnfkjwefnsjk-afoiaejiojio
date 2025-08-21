//Code Llama-13B DATASET v1.0 Category: Hotel Management System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 100
#define MAX_BOOKINGS 100

typedef struct {
    int id;
    char name[50];
    char address[100];
    char contact[20];
} Guest;

typedef struct {
    int id;
    int type;
    int capacity;
    int price;
    int status;
} Room;

typedef struct {
    int id;
    int guest_id;
    int room_id;
    int checkin_date;
    int checkout_date;
} Booking;

void init_guests(Guest guests[], int n) {
    for (int i = 0; i < n; i++) {
        guests[i].id = i + 1;
        strcpy(guests[i].name, "Guest");
        strcpy(guests[i].address, "");
        strcpy(guests[i].contact, "");
    }
}

void init_rooms(Room rooms[], int n) {
    for (int i = 0; i < n; i++) {
        rooms[i].id = i + 1;
        rooms[i].type = 0;
        rooms[i].capacity = 1;
        rooms[i].price = 100;
        rooms[i].status = 0;
    }
}

void init_bookings(Booking bookings[], int n) {
    for (int i = 0; i < n; i++) {
        bookings[i].id = i + 1;
        bookings[i].guest_id = 0;
        bookings[i].room_id = 0;
        bookings[i].checkin_date = 0;
        bookings[i].checkout_date = 0;
    }
}

void print_guests(Guest guests[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d\t%s\t%s\t%s\n", guests[i].id, guests[i].name, guests[i].address, guests[i].contact);
    }
}

void print_rooms(Room rooms[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", rooms[i].id, rooms[i].type, rooms[i].capacity, rooms[i].price, rooms[i].status);
    }
}

void print_bookings(Booking bookings[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%d\t%d\t%d\t%d\t%d\n", bookings[i].id, bookings[i].guest_id, bookings[i].room_id, bookings[i].checkin_date, bookings[i].checkout_date);
    }
}

int main() {
    Guest guests[MAX_GUESTS];
    Room rooms[MAX_ROOMS];
    Booking bookings[MAX_BOOKINGS];

    init_guests(guests, MAX_GUESTS);
    init_rooms(rooms, MAX_ROOMS);
    init_bookings(bookings, MAX_BOOKINGS);

    print_guests(guests, MAX_GUESTS);
    print_rooms(rooms, MAX_ROOMS);
    print_bookings(bookings, MAX_BOOKINGS);

    return 0;
}