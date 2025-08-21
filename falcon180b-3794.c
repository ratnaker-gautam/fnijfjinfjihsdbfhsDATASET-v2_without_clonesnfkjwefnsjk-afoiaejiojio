//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 100
#define MAX_GUESTS 100

typedef struct {
    int roomNumber;
    char name[20];
    int daysStayed;
} Guest;

typedef struct {
    int roomNumber;
    int isAvailable;
    int daysBooked;
    Guest guest;
} Room;

Room rooms[MAX_ROOMS];
int numGuests = 0;
int numRooms = 0;

void initialize() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].isAvailable = 1;
        rooms[i].daysBooked = 0;
        strcpy(rooms[i].guest.name, "");
    }
    numGuests = 0;
    numRooms = MAX_ROOMS;
}

void addGuest() {
    Guest guest;
    printf("Enter the name of the guest: ");
    scanf("%s", guest.name);
    int roomNumber = findAvailableRoom();
    if (roomNumber == -1) {
        printf("No rooms available.\n");
        return;
    }
    rooms[roomNumber].isAvailable = 0;
    rooms[roomNumber].guest = guest;
    rooms[roomNumber].daysBooked = 0;
    numGuests++;
}

int findAvailableRoom() {
    for (int i = 0; i < numRooms; i++) {
        if (rooms[i].isAvailable) {
            return i;
        }
    }
    return -1;
}

void checkOut(int roomNumber) {
    rooms[roomNumber].isAvailable = 1;
    rooms[roomNumber].guest.name[0] = '\0';
    rooms[roomNumber].daysBooked = 0;
    numGuests--;
}

void displayGuests() {
    printf("Guests:\n");
    for (int i = 0; i < numGuests; i++) {
        printf("%s\n", rooms[i].guest.name);
    }
}

int main() {
    initialize();
    int choice;
    while (1) {
        printf("1. Add guest\n2. Check out\n3. Display guests\n4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            addGuest();
            break;
        case 2:
            printf("Enter the room number: ");
            int roomNumber;
            scanf("%d", &roomNumber);
            checkOut(roomNumber);
            break;
        case 3:
            displayGuests();
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}