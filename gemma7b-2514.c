//Gemma-7B DATASET v1.0 Category: Hotel Management System ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 2

typedef struct Room {
    int number;
    char status;
    struct Guest {
        char name[MAX_GUESTS];
        int occupancy;
    } guests[MAX_GUESTS];
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].number = i + 1;
        rooms[i].status = 'O';
        for (int j = 0; j < MAX_GUESTS; j++) {
            rooms[i].guests[j].name[0] = '\0';
            rooms[i].guests[j].occupancy = 0;
        }
    }
}

void checkIn(char name, int roomNumber) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].number == roomNumber && rooms[i].status == 'O') {
            for (int j = 0; j < MAX_GUESTS; j++) {
                if (rooms[i].guests[j].name[0] == '\0') {
                    strcpy(rooms[i].guests[j].name, name);
                    rooms[i].guests[j].occupancy = 1;
                    rooms[i].status = 'C';
                    printf("Room %d has been booked by %s.\n", roomNumber, name);
                    return;
                }
            }
        }
    }

    printf("Sorry, the room is full.\n");
}

void checkOut(char name) {
    for (int i = 0; i < MAX_ROOMS; i++) {
        for (int j = 0; j < MAX_GUESTS; j++) {
            if (strcmp(rooms[i].guests[j].name, name) == 0) {
                rooms[i].guests[j].name[0] = '\0';
                rooms[i].guests[j].occupancy = 0;
                rooms[i].status = 'O';
                printf("Room %d has been vacated by %s.\n", rooms[i].number, name);
                return;
            }
        }
    }

    printf("Sorry, the guest is not found.\n");
}

int main() {
    initializeRooms();

    char command;
    int roomNumber;
    char name[MAX_GUESTS];

    printf("Enter command (C/O): ");
    scanf("%c", &command);

    switch (command) {
        case 'C':
            printf("Enter room number: ");
            scanf("%d", &roomNumber);
            printf("Enter name: ");
            scanf("%s", name);
            checkOut(name);
            break;
        case 'O':
            printf("Enter name: ");
            scanf("%s", name);
            checkIn(name, roomNumber);
            break;
        default:
            printf("Invalid command.\n");
    }

    return 0;
}