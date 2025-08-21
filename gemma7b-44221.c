//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 2

typedef struct Room {
    int room_no;
    int no_of_guests;
    char status;
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_no = i + 1;
        rooms[i].no_of_guests = 0;
        rooms[i].status = 'O';
    }
}

void check_in(int room_no, int no_of_guests) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_no == room_no) {
            if (rooms[i].no_of_guests < no_of_guests) {
                rooms[i].no_of_guests = no_of_guests;
                rooms[i].status = 'C';
            } else {
                printf("Sorry, the room is full.\n");
            }
        }
    }
}

void check_out(int room_no) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_no == room_no) {
            rooms[i].no_of_guests = 0;
            rooms[i].status = 'O';
        }
    }
}

int main() {
    initialize_rooms();

    check_in(10, 2);
    check_in(12, 1);
    check_out(10);
    check_in(10, 2);

    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room No: %d, No. of Guests: %d, Status: %c\n", rooms[i].room_no, rooms[i].no_of_guests, rooms[i].status);
    }

    return 0;
}