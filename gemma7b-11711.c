//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_GUESTS 2

typedef struct Room {
    int room_no;
    char status;
    struct Guest {
        char name[MAX_GUESTS];
        int no_of_guests;
    } guests;
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_no = i + 1;
        rooms[i].status = 'O';
        rooms[i].guests.name[0] = '\0';
        rooms[i].guests.no_of_guests = 0;
    }
}

void display_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room No. %d: ", rooms[i].room_no);
        printf("Status: %c ", rooms[i].status);
        printf("Guests: %d ", rooms[i].guests.no_of_guests);
        printf("\n");
    }
}

void book_room(int room_no, int no_of_guests, char *guest_name) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_no == room_no && rooms[i].status == 'O') {
            rooms[i].status = 'B';
            rooms[i].guests.no_of_guests = no_of_guests;
            strcpy(rooms[i].guests.name, guest_name);
            return;
        }
    }

    printf("Error: Room not available.\n");
}

int main() {
    initialize_rooms();

    book_room(1, 2, "John Doe");
    book_room(2, 1, "Jane Doe");

    display_rooms();

    return 0;
}