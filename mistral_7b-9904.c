//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    int room_number;
    int arrival_date;
    int departure_date;
} Guest;

typedef struct {
    int id;
    int is_occupied;
    Guest current_guest;
} Room;

typedef struct {
    Room rooms[100];
} Hotel;

Hotel hotel;

void initialize_hotel() {
    for (int i = 0; i < 100; i++) {
        hotel.rooms[i].id = i + 1;
        hotel.rooms[i].is_occupied = 0;
    }
}

int find_empty_room(Hotel *hotel) {
    for (int i = 0; i < 100; i++) {
        if (hotel->rooms[i].is_occupied == 0) {
            return i;
        }
    }
    return -1;
}

void add_guest(Hotel *hotel, const char *name, int arrival_date, int departure_date) {
    int empty_room = find_empty_room(hotel);
    if (empty_room == -1) {
        printf("No empty rooms available.\n");
        return;
    }

    strcpy(hotel->rooms[empty_room].current_guest.name, name);
    hotel->rooms[empty_room].current_guest.arrival_date = arrival_date;
    hotel->rooms[empty_room].current_guest.departure_date = departure_date;
    hotel->rooms[empty_room].is_occupied = 1;
}

void remove_guest(Hotel *hotel, int room_number) {
    if (room_number < 1 || room_number > 100) {
        printf("Invalid room number.\n");
        return;
    }

    if (hotel->rooms[room_number - 1].is_occupied == 0) {
        printf("Room %d is already empty.\n", room_number);
        return;
    }

    printf("Checking out guest %s from Room %d.\n", hotel->rooms[room_number - 1].current_guest.name, room_number);
    hotel->rooms[room_number - 1].is_occupied = 0;
}

void print_occupied_rooms(Hotel hotel) {
    printf("Occupied rooms:\n");
    for (int i = 0; i < 100; i++) {
        if (hotel.rooms[i].is_occupied == 1) {
            printf("Room %d: %s\n", hotel.rooms[i].id, hotel.rooms[i].current_guest.name);
        }
    }
}

int main() {
    initialize_hotel();
    add_guest(&hotel, "John Doe", 1, 5);
    add_guest(&hotel, "Jane Doe", 3, 8);
    add_guest(&hotel, "Bob Smith", 2, 10);

    print_occupied_rooms(hotel);

    remove_guest(&hotel, 3);

    print_occupied_rooms(hotel);

    return 0;
}