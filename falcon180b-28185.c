//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100
#define MAX_BOOKINGS 100

typedef struct {
    int room_number;
    char guest_name[50];
    int booking_id;
} Booking;

typedef struct {
    int id;
    char name[50];
    int age;
    char address[100];
} Guest;

typedef struct {
    int id;
    char name[50];
    int price;
    int availability;
} Room;

Booking bookings[MAX_BOOKINGS];
Guest guests[MAX_GUESTS];
Room rooms[MAX_ROOMS];

int num_bookings = 0;
int num_guests = 0;
int num_rooms = 0;

void add_booking(int room_number, char* guest_name, int booking_id) {
    bookings[num_bookings].room_number = room_number;
    strcpy(bookings[num_bookings].guest_name, guest_name);
    bookings[num_bookings].booking_id = booking_id;
    num_bookings++;
}

void add_guest(char* name, int age, char* address) {
    strcpy(guests[num_guests].name, name);
    guests[num_guests].age = age;
    strcpy(guests[num_guests].address, address);
    num_guests++;
}

void add_room(int id, char* name, int price, int availability) {
    rooms[num_rooms].id = id;
    strcpy(rooms[num_rooms].name, name);
    rooms[num_rooms].price = price;
    rooms[num_rooms].availability = availability;
    num_rooms++;
}

int main() {
    add_guest("John Doe", 30, "123 Main St.");
    add_guest("Jane Doe", 28, "456 Elm St.");
    add_room(1, "Standard Room", 100, 10);
    add_room(2, "Deluxe Room", 200, 5);
    add_booking(1, "John Doe", 1);
    add_booking(2, "Jane Doe", 2);
    return 0;
}