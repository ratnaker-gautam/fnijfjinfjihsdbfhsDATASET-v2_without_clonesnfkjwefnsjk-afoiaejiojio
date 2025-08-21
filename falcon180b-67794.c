//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ROOMS 50
#define MAX_GUESTS 100

struct Room {
    int roomNumber;
    int isOccupied;
    int guestID;
    char guestName[50];
};

struct Guest {
    int guestID;
    char guestName[50];
    int numOfRooms;
    int roomNumbers[MAX_ROOMS];
};

int main() {
    srand(time(NULL));
    int numOfGuests = rand() % MAX_GUESTS + 1;
    printf("Number of guests: %d\n", numOfGuests);

    struct Guest guests[numOfGuests];
    for (int i = 0; i < numOfGuests; i++) {
        guests[i].guestID = i + 1;
        sprintf(guests[i].guestName, "Guest %d", i + 1);
        guests[i].numOfRooms = rand() % MAX_ROOMS + 1;
        for (int j = 0; j < guests[i].numOfRooms; j++) {
            guests[i].roomNumbers[j] = rand() % MAX_ROOMS + 1;
        }
    }

    struct Room rooms[MAX_ROOMS];
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = i + 1;
        rooms[i].isOccupied = 0;
    }

    for (int i = 0; i < numOfGuests; i++) {
        for (int j = 0; j < guests[i].numOfRooms; j++) {
            int roomNumber = guests[i].roomNumbers[j];
            rooms[roomNumber - 1].isOccupied = 1;
            rooms[roomNumber - 1].guestID = guests[i].guestID;
            strcpy(rooms[roomNumber - 1].guestName, guests[i].guestName);
        }
    }

    printf("\nRooms:\n");
    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].isOccupied) {
            printf("%d: Guest ID: %d, Guest Name: %s\n", rooms[i].roomNumber, rooms[i].guestID, rooms[i].guestName);
        } else {
            printf("%d: Available\n", rooms[i].roomNumber);
        }
    }

    return 0;
}