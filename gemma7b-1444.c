//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

typedef struct room {
    int number;
    char status;
    float price;
} room_t;

room_t rooms[MAX];

void initialize_rooms() {
    for (int i = 0; i < MAX; i++) {
        rooms[i].number = i + 1;
        rooms[i].status = 'O';
        rooms[i].price = 100 + i;
    }
}

int check_room_status(int room_number) {
    for (int i = 0; i < MAX; i++) {
        if (rooms[i].number == room_number) {
            return rooms[i].status;
        }
    }
    return -1;
}

void book_room(int room_number, char status) {
    for (int i = 0; i < MAX; i++) {
        if (rooms[i].number == room_number) {
            rooms[i].status = status;
            break;
        }
    }
}

int main() {
    initialize_rooms();

    // Book a room
    book_room(5, 'B');

    // Check the room status
    if (check_room_status(5) == 'B') {
        printf("Room 5 is booked.\n");
    } else {
        printf("Room 5 is not booked.\n");
    }

    return 0;
}