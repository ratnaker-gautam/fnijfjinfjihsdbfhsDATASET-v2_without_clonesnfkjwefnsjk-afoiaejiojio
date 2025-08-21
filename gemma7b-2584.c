//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: active
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROOMS 10

typedef struct Room {
    int room_no;
    char status;
    float rate;
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_no = i + 1;
        rooms[i].status = 'O';
        rooms[i].rate = 1000;
    }
}

int checkRoomStatus(int room_no) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_no == room_no) {
            return rooms[i].status;
        }
    }

    return -1;
}

void bookRoom(int room_no, char status, float rate) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_no == room_no) {
            rooms[i].status = status;
            rooms[i].rate = rate;
            return;
        }
    }

    printf("Error: Room not found.\n");
}

int main() {
    initializeRooms();

    bookRoom(1, 'B', 1500);
    bookRoom(3, 'A', 1200);
    bookRoom(4, 'O', 1000);

    if (checkRoomStatus(1) == 'B') {
        printf("Room 1 is booked.\n");
    }

    return 0;
}