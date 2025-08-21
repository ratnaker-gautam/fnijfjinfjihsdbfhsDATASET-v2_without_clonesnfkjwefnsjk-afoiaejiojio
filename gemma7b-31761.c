//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

typedef struct room {
    int number;
    char type;
    int available;
} room_t;

room_t rooms[MAX];

void initialize_rooms() {
    for (int i = 0; i < MAX; i++) {
        rooms[i].number = i + 1;
        rooms[i].type = 'A';
        rooms[i].available = 1;
    }
}

int check_room_availability(int room_number) {
    for (int i = 0; i < MAX; i++) {
        if (rooms[i].number == room_number && rooms[i].available) {
            return 1;
        }
    }

    return 0;
}

void book_room(int room_number) {
    for (int i = 0; i < MAX; i++) {
        if (rooms[i].number == room_number) {
            rooms[i].available = 0;
            printf("Room booked: %d\n", rooms[i].number);
            break;
        }
    }
}

int main() {
    initialize_rooms();

    book_room(5);
    book_room(2);
    book_room(4);

    for (int i = 0; i < MAX; i++) {
        printf("Room number: %d, Type: %c, Available: %d\n", rooms[i].number, rooms[i].type, rooms[i].available);
    }

    return 0;
}