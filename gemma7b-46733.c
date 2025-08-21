//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_GUESTS 2

typedef struct Room {
    int number;
    char status;
    struct Guest {
        char name[MAX_GUESTS];
        int num_guests;
    } guests[MAX_GUESTS];
} Room;

Room rooms[MAX_ROOMS];

void init_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].number = i + 1;
        rooms[i].status = 'O';
        rooms[i].guests[0].name[0] = '\0';
        rooms[i].guests[0].num_guests = 0;
    }
}

void book_room(char *name, int num_guests) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].status == 'O' && rooms[i].guests[0].name[0] == '\0') {
            rooms[i].status = 'B';
            rooms[i].guests[0].name[0] = name;
            rooms[i].guests[0].num_guests = num_guests;
            return;
        }
    }

    printf("No rooms available\n");
}

int main() {
    init_rooms();

    book_room("John Doe", 2);
    book_room("Jane Doe", 1);

    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: ", rooms[i].number);
        if (rooms[i].status == 'B') {
            printf("Busy\n");
        } else {
            printf("Available\n");
        }
    }

    return 0;
}