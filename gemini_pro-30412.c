//GEMINI-pro DATASET v1.0 Category: Hotel Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Room {
    int room_number;
    int capacity;
    int price;
    char *type;
    int is_occupied;
} Room;

typedef struct Guest {
    char *name;
    char *address;
    char *phone_number;
    int num_nights;
    int room_number;
    int is_checked_in;
} Guest;

typedef struct Hotel {
    char *name;
    int num_rooms;
    Room *rooms;
    int num_guests;
    Guest *guests;
} Hotel;

Hotel *create_hotel(char *name, int num_rooms) {
    Hotel *hotel = (Hotel *)malloc(sizeof(Hotel));
    hotel->name = name;
    hotel->num_rooms = num_rooms;
    hotel->rooms = (Room *)malloc(sizeof(Room) * num_rooms);
    hotel->num_guests = 0;
    hotel->guests = NULL;
    return hotel;
}

void destroy_hotel(Hotel *hotel) {
    free(hotel->name);
    for (int i = 0; i < hotel->num_rooms; i++) {
        free(hotel->rooms[i].type);
    }
    free(hotel->rooms);
    for (int i = 0; i < hotel->num_guests; i++) {
        free(hotel->guests[i].name);
        free(hotel->guests[i].address);
        free(hotel->guests[i].phone_number);
    }
    free(hotel->guests);
    free(hotel);
}

Room *create_room(int room_number, int capacity, int price, char *type) {
    Room *room = (Room *)malloc(sizeof(Room));
    room->room_number = room_number;
    room->capacity = capacity;
    room->price = price;
    room->type = type;
    room->is_occupied = 0;
    return room;
}

void destroy_room(Room *room) {
    free(room->type);
    free(room);
}

Guest *create_guest(char *name, char *address, char *phone_number, int num_nights, int room_number) {
    Guest *guest = (Guest *)malloc(sizeof(Guest));
    guest->name = name;
    guest->address = address;
    guest->phone_number = phone_number;
    guest->num_nights = num_nights;
    guest->room_number = room_number;
    guest->is_checked_in = 0;
    return guest;
}

void destroy_guest(Guest *guest) {
    free(guest->name);
    free(guest->address);
    free(guest->phone_number);
    free(guest);
}

int check_in_guest(Hotel *hotel, Guest *guest) {
    if (guest->is_checked_in) {
        return -1;
    }

    for (int i = 0; i < hotel->num_rooms; i++) {
        Room *room = &hotel->rooms[i];
        if (room->room_number == guest->room_number && !room->is_occupied) {
            room->is_occupied = 1;
            guest->is_checked_in = 1;
            return 0;
        }
    }

    return -1;
}

int check_out_guest(Hotel *hotel, Guest *guest) {
    if (!guest->is_checked_in) {
        return -1;
    }

    for (int i = 0; i < hotel->num_rooms; i++) {
        Room *room = &hotel->rooms[i];
        if (room->room_number == guest->room_number && room->is_occupied) {
            room->is_occupied = 0;
            guest->is_checked_in = 0;
            return 0;
        }
    }

    return -1;
}

int main() {
    Hotel *hotel = create_hotel("The Grand Budapest Hotel", 100);

    // Create some rooms
    Room *room1 = create_room(101, 2, 100, "Standard");
    Room *room2 = create_room(102, 4, 150, "Deluxe");
    Room *room3 = create_room(103, 6, 200, "Suite");

    // Add the rooms to the hotel
    hotel->rooms[0] = *room1;
    hotel->rooms[1] = *room2;
    hotel->rooms[2] = *room3;

    // Create some guests
    Guest *guest1 = create_guest("John Smith", "123 Main Street", "555-1212", 3, 101);
    Guest *guest2 = create_guest("Jane Doe", "456 Elm Street", "555-1213", 5, 102);
    Guest *guest3 = create_guest("Bill Jones", "789 Oak Street", "555-1214", 7, 103);

    // Check in the guests
    check_in_guest(hotel, guest1);
    check_in_guest(hotel, guest2);
    check_in_guest(hotel, guest3);

    // Check out the guests
    check_out_guest(hotel, guest1);
    check_out_guest(hotel, guest2);
    check_out_guest(hotel, guest3);

    // Destroy the guests
    destroy_guest(guest1);
    destroy_guest(guest2);
    destroy_guest(guest3);

    // Destroy the rooms
    destroy_room(room1);
    destroy_room(room2);
    destroy_room(room3);

    // Destroy the hotel
    destroy_hotel(hotel);

    return 0;
}