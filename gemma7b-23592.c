//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: configurable
#include <stdio.h>
#include <string.h>

#define MAX_GUESTS 100
#define MAX_ROOMS 20

typedef struct Guest {
    char name[50];
    int room_no;
    int num_nights;
} Guest;

typedef struct Room {
    int room_no;
    int available;
    Guest guests[MAX_GUESTS];
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].available = 1;
    }
}

void book_room(Guest guest) {
    int available = 0;
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].available && rooms[i].room_no == guest.room_no) {
            available = 1;
            rooms[i].available = 0;
            rooms[i].guests[guest.num_nights - 1] = guest;
            break;
        }
    }
    if (!available) {
        printf("Error: Room not available.\n");
    }
}

void check_in(Guest guest) {
    book_room(guest);
    printf("Welcome, %s. Your room number is %d.\n", guest.name, guest.room_no);
}

int main() {
    initialize_rooms();
    Guest guest1 = {"John Doe", 1, 3};
    Guest guest2 = {"Jane Doe", 2, 2};
    check_in(guest1);
    check_in(guest2);
    return 0;
}