//MISTRAL-7B DATASET v1.0 Category: Hotel Management System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#define MAX_ROOMS 100
#define MAX_GUESTS 5

typedef struct {
    int number;
    int occupied;
    char guests[MAX_GUESTS][20];
} Room;

Room rooms[MAX_ROOMS];

void initializeRooms() {
    int i;
    for (i = 0; i < MAX_ROOMS; i++) {
        rooms[i].number = i + 1;
        rooms[i].occupied = 0;
    }
}

void checkIn(int roomNumber, char name[20]) {
    int i;
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || rooms[roomNumber - 1].occupied) {
        printf("Error: Room %d not found or already occupied.\n", roomNumber);
        return;
    }
    strcpy(rooms[roomNumber - 1].guests[0], name);
    rooms[roomNumber - 1].occupied = 1;
}

void checkOut(int roomNumber) {
    int i;
    if (roomNumber < 1 || roomNumber > MAX_ROOMS || !rooms[roomNumber - 1].occupied) {
        printf("Error: Room %d not found or already vacant.\n", roomNumber);
        return;
    }
    rooms[roomNumber - 1].occupied = 0;
}

int main() {
    int choice, roomNumber, i;
    char name[20];

    initializeRooms();

    while (1) {
        printf("\n1. Check In\n2. Check Out\n3. Exit\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter room number: ");
                scanf("%d", &roomNumber);
                printf("Enter guest name: ");
                scanf("%s", name);
                checkIn(roomNumber, name);
                break;
            case 2:
                printf("Enter room number: ");
                scanf("%d", &roomNumber);
                checkOut(roomNumber);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice. Try again.\n");
        }
    }

    return 0;
}