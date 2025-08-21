//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 10
#define MAX_GUESTS 2

typedef struct Room {
    int room_number;
    char status;
    struct Guest {
        char name[MAX_GUESTS];
        int room_number;
    } guests[MAX_GUESTS];
} Room;

Room rooms[MAX_ROOMS];

void initialize_rooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].room_number = i + 1;
        rooms[i].status = 'O';
    }
}

void check_in(char *name, int room_number) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].room_number == room_number) {
            rooms[i].status = 'C';
            strcpy(rooms[i].guests[0].name, name);
            rooms[i].guests[0].room_number = room_number;
            break;
        }
    }
}

void check_out(char *name) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        for (int j = 0; j < MAX_GUESTS; j++) {
            if (strcmp(rooms[i].guests[j].name, name) == 0) {
                rooms[i].status = 'O';
                rooms[i].guests[j].name[0] = '\0';
                rooms[i].guests[j].room_number = 0;
                break;
            }
        }
    }
}

int main() {
    initialize_rooms();

    check_in("John Doe", 1);
    check_in("Jane Doe", 2);

    check_out("Jane Doe");

    for (int i = 0; i < MAX_ROOMS; i++) {
        printf("Room %d: ", rooms[i].room_number);
        printf("Status: %c", rooms[i].status);
        printf(", Guests: ");
        for (int j = 0; j < MAX_GUESTS; j++) {
            if (rooms[i].guests[j].name[0] != '\0') {
                printf("%s ", rooms[i].guests[j].name);
            }
        }
        printf("\n");
    }

    return 0;
}