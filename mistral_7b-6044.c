//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    int room_number;
    char status;
} Room;

void initialize_rooms(Room rooms[MAX_ROOMS]);
int find_available_room(Room rooms[MAX_ROOMS]);
void book_room(Room rooms[MAX_ROOMS], char name[MAX_NAME_LENGTH], int days);
void check_in(Room rooms[MAX_ROOMS]);
void check_out(Room rooms[MAX_ROOMS]);
void display_rooms(Room rooms[MAX_ROOMS]);

Room rooms[MAX_ROOMS] = {0};

void initialize_rooms(Room rooms[MAX_ROOMS]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].status = 'V';
    }
}

int find_available_room(Room rooms[MAX_ROOMS]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].status == 'V') {
            rooms[i].status = 'O';
            return i + 1;
        }
    }
    return -1;
}

void book_room(Room rooms[MAX_ROOMS], char name[MAX_NAME_LENGTH], int days) {
    int room_number = find_available_room(rooms);
    if (room_number != -1) {
        printf("Booking room %d for %s\n", room_number, name);
        rooms[room_number - 1].status = 'B';
    } else {
        printf("No available rooms.\n");
    }
}

void check_in(Room rooms[MAX_ROOMS]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].status == 'B') {
            rooms[i].status = 'I';
            break;
        }
    }
}

void check_out(Room rooms[MAX_ROOMS]) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].status == 'I') {
            rooms[i].status = 'V';
            break;
        }
    }
}

void display_rooms(Room rooms[MAX_ROOMS]) {
    printf("Current room status:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: %c\n", rooms[i].room_number, rooms[i].status);
    }
}

int main() {
    initialize_rooms(rooms);
    char name[MAX_NAME_LENGTH] = "John Doe";
    int days = 3;

    printf("Before booking:\n");
    display_rooms(rooms);

    book_room(rooms, name, days);
    check_in(rooms);

    printf("After booking and check-in:\n");
    display_rooms(rooms);

    check_out(rooms);

    printf("After check-out:\n");
    display_rooms(rooms);

    return 0;
}