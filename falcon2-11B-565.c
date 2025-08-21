//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_ROOM_NAME 20
#define MAX_ROOM_NUMBER 5
#define MAX_GUESTS 3

struct Room {
    char name[MAX_ROOM_NAME];
    int number;
    int guests;
};

struct Hotel {
    struct Room rooms[MAX_ROOMS];
    int num_rooms;
};

void add_room(struct Hotel *hotel, const char *name, int number, int guests) {
    if (hotel->num_rooms == MAX_ROOMS) {
        printf("Hotel is full.\n");
        return;
    }

    struct Room new_room;
    strncpy(new_room.name, name, MAX_ROOM_NAME);
    new_room.number = number;
    new_room.guests = guests;

    hotel->rooms[hotel->num_rooms] = new_room;
    hotel->num_rooms++;

    printf("Added room '%s' with number %d and %d guests.\n", new_room.name, new_room.number, new_room.guests);
}

void delete_room(struct Hotel *hotel, int number) {
    if (number < 0 || number >= hotel->num_rooms) {
        printf("Invalid room number.\n");
        return;
    }

    struct Room *room = &hotel->rooms[number];
    if (room->guests == 0) {
        printf("Room %d is already empty.\n", number);
        return;
    }

    printf("Deleting room %d.\n", number);
    for (int i = number; i < hotel->num_rooms - 1; i++) {
        hotel->rooms[i] = hotel->rooms[i + 1];
    }
    hotel->num_rooms--;
}

void search_room(struct Hotel *hotel, int number) {
    if (number < 0 || number >= hotel->num_rooms) {
        printf("Invalid room number.\n");
        return;
    }

    struct Room *room = &hotel->rooms[number];
    printf("Room %d is named '%s' and has %d guests.\n", number, room->name, room->guests);
}

void check_availability(struct Hotel *hotel, int number) {
    if (number < 0 || number >= hotel->num_rooms) {
        printf("Invalid room number.\n");
        return;
    }

    struct Room *room = &hotel->rooms[number];
    if (room->guests!= 0) {
        printf("Room %d is occupied with %d guests.\n", number, room->guests);
    } else {
        printf("Room %d is available.\n", number);
    }
}

int main() {
    struct Hotel hotel;
    hotel.num_rooms = 0;

    add_room(&hotel, "Standard", 101, 2);
    add_room(&hotel, "Suite", 201, 1);
    add_room(&hotel, "Deluxe", 301, 3);
    add_room(&hotel, "Executive", 401, 2);
    add_room(&hotel, "Presidential", 501, 4);

    printf("Hotel rooms:\n");
    for (int i = 0; i < hotel.num_rooms; i++) {
        printf("Room %d: %s\n", i + 1, hotel.rooms[i].name);
    }

    search_room(&hotel, 2);
    delete_room(&hotel, 2);
    search_room(&hotel, 2);
    check_availability(&hotel, 3);

    return 0;
}