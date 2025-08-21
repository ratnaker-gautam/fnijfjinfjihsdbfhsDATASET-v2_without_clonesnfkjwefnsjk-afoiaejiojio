//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10

typedef struct Room {
    char room_number[5];
    char room_type[20];
    int available;
    int price;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].available = 1;
    }
}

void bookRoom(char *room_number, char *room_type, int num_days) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (strcmp(rooms[i].room_number, room_number) == 0) {
            if (rooms[i].available) {
                rooms[i].available = 0;
                printf("Room booked successfully!\n");
                return;
            } else {
                printf("Room is not available.\n");
                return;
            }
        }
    }

    printf("Room not found.\n");
    return;
}

int main() {
    initializeRooms();

    bookRoom("101", "Deluxe", 3);
    bookRoom("202", "Standard", 2);
    bookRoom("303", "Family", 4);

    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room number: %s, Room type: %s, Available: %d, Price: %d\n", rooms[i].room_number, rooms[i].room_type, rooms[i].available, rooms[i].price);
    }

    return 0;
}