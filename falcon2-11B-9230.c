//Falcon2-11B DATASET v1.0 Category: Hotel Management System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 50
#define MAX_ROOM_CAPACITY 100
#define MAX_NAME_LENGTH 20

typedef struct _Room {
    int room_number;
    int room_capacity;
    int num_guests;
    char name[MAX_NAME_LENGTH];
} Room;

typedef struct _Hotel {
    Room rooms[MAX_ROOMS];
    int num_rooms;
} Hotel;

int main() {
    Hotel hotel;
    int room_num = 0;
    int room_cap = 0;
    int guest_num = 0;
    char name[MAX_NAME_LENGTH];

    hotel.num_rooms = 0;

    // Create rooms
    for (room_num = 0; room_num < MAX_ROOMS; room_num++) {
        hotel.rooms[room_num].room_number = room_num;
        hotel.rooms[room_num].room_capacity = MAX_ROOM_CAPACITY;
        hotel.rooms[room_num].num_guests = 0;
        strncpy(hotel.rooms[room_num].name, "Unoccupied", MAX_NAME_LENGTH);
        printf("Room %d created.\n", room_num);
    }

    // Add guests to rooms
    printf("Enter room number: ");
    scanf("%d", &room_num);
    printf("Enter name: ");
    fgets(name, MAX_NAME_LENGTH, stdin);
    name[strcspn(name, "\n")] = '\0';
    printf("Enter capacity: ");
    scanf("%d", &room_cap);
    hotel.rooms[room_num].room_capacity = room_cap;
    printf("Enter number of guests: ");
    scanf("%d", &guest_num);
    hotel.rooms[room_num].num_guests = guest_num;
    strncpy(hotel.rooms[room_num].name, name, MAX_NAME_LENGTH);
    printf("Guest '%s' added to Room %d.\n", name, room_num);

    // Print hotel information
    printf("Hotel Information:\n");
    printf("Rooms: %d\n", hotel.num_rooms);
    for (room_num = 0; room_num < hotel.num_rooms; room_num++) {
        printf("Room %d:\n", room_num);
        printf("Number: %d\n", hotel.rooms[room_num].room_number);
        printf("Capacity: %d\n", hotel.rooms[room_num].room_capacity);
        printf("Occupants: %d\n", hotel.rooms[room_num].num_guests);
        printf("Name: %s\n", hotel.rooms[room_num].name);
    }

    return 0;
}