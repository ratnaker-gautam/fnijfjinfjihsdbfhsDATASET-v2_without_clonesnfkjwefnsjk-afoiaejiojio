//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 20

typedef struct Room {
    int number;
    char status;
    char type;
    float rate;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].number = i + 1;
        rooms[i].status = 'O';
        rooms[i].type = 'D';
        rooms[i].rate = 100.0f;
    }
}

void displayRooms() {
    printf("Available rooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].status == 'O') {
            printf("Room %d: $%.2f, Type: %c\n", rooms[i].number, rooms[i].rate, rooms[i].type);
        }
    }
}

void bookRoom(int roomNumber, char status) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].number == roomNumber) {
            rooms[i].status = status;
            printf("Room %d booked.\n", roomNumber);
            return;
        }
    }

    printf("Error: Room not found.\n");
}

int main() {
    initializeRooms();
    displayRooms();
    bookRoom(1, 'B');
    displayRooms();
    bookRoom(5, 'R');
    displayRooms();

    return 0;
}